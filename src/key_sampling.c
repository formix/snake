/***************************************************************************
 *
 * Snake Game
 * Copyright (C) 2025 Formix
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *****************************************************************************/

/**
 * @file key_sampling.c
 * @brief Implementation of terminal raw mode and non-blocking key sampling
 *
 * Two implementations share the same interface:
 * - Windows: Win32 console API (@c SetConsoleMode) and @c conio.h
 *   (@c _kbhit / @c _getch).
 * - Linux and macOS (POSIX): @c termios and the @c FIONREAD ioctl.
 *
 * All platform-specific code is confined to this file, so the rest of the
 * game never needs any preprocessor directive to read the keyboard.
 */

#include "key_sampling.h"

/** Non-zero while the terminal is in raw mode (set by initialize_terminal()). */
static int terminal_initialized = 0;

#if defined(_WIN32)

/* ------------------------------------------------------------------------ */
/* Windows implementation                                                    */
/* ------------------------------------------------------------------------ */

#include <windows.h>
#include <conio.h>

#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif

/** Console input mode saved by initialize_terminal(). */
static DWORD original_input_mode;
/** Console output mode saved by initialize_terminal(). */
static DWORD original_output_mode;

void initialize_terminal()
{
    if (!terminal_initialized) {
        HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
        HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        GetConsoleMode(input, &original_input_mode);
        GetConsoleMode(output, &original_output_mode);

        // Turn off line buffering and echo so keys arrive one at a time, silently
        SetConsoleMode(input, original_input_mode & ~(ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT));
        // Let the console interpret the ANSI/VT100 sequences used for rendering
        SetConsoleMode(output, original_output_mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        // Discard keys typed before the game started
        FlushConsoleInputBuffer(input);
        terminal_initialized = 1;
    }
}

void restore_terminal()
{
    if (terminal_initialized) {
        // Put back the exact console modes found at initialization
        SetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), original_input_mode);
        SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), original_output_mode);
        terminal_initialized = 0;
    }
}

int read_key()
{
    // Refuse to read until the terminal is in raw mode
    if (!terminal_initialized) {
        return -2; // Terminal not initialized
    }

    // _kbhit() tells whether a key is waiting, so _getch() never blocks
    if (_kbhit()) {
        return _getch();
    }

    return -1; // No key pressed
}

#else

/* ------------------------------------------------------------------------ */
/* POSIX implementation (Linux, macOS)                                       */
/* ------------------------------------------------------------------------ */

#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#if defined(__APPLE__)
#include <sys/filio.h> // FIONREAD lives here on macOS and the BSDs
#endif

/** Terminal settings saved by initialize_terminal(). */
static struct termios original_termios;

void initialize_terminal()
{
    if (!terminal_initialized) {
        struct termios raw_termios;
        tcgetattr(STDIN_FILENO, &original_termios);
        raw_termios = original_termios;
        // Turn off line buffering and echo so keys arrive one at a time, silently
        raw_termios.c_lflag &= ~(ICANON | ECHO);
        // Discard keys typed before the game started (TCSAFLUSH)
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
        terminal_initialized = 1;
    }
}

void restore_terminal()
{
    if (terminal_initialized) {
        // Put back the exact settings found at initialization
        tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
        terminal_initialized = 0;
    }
}

int read_key()
{
    // Refuse to read until the terminal is in raw mode
    if (!terminal_initialized) {
        return -2; // Terminal not initialized
    }

    // Ask the kernel how many bytes are waiting, so getchar() never blocks
    int bytes_available = 0;
    ioctl(STDIN_FILENO, FIONREAD, &bytes_available);
    if (bytes_available > 0) {
        return getchar();
    }

    return -1; // No key pressed
}

#endif
