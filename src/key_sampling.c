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

#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "key_sampling.h"

/**
 * @file key_sampling.c
 * @brief Implementation of terminal raw mode and non-blocking key sampling
 */

/** Non-zero while the terminal is in raw mode (set by initialize_terminal()). */
static int terminal_initialized = 0;

void initialize_terminal()
{
    if(!terminal_initialized) {
        static struct termios current_termios;
        tcgetattr(STDIN_FILENO, &current_termios);
        // Turn off line buffering and echo so keys arrive one at a time, silently
        current_termios.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &current_termios);
        terminal_initialized = 1;
    }
}

void restore_terminal()
{
    if (terminal_initialized) {
        static struct termios current_termios;
        tcgetattr(STDIN_FILENO, &current_termios);
        // Turn line buffering and echo back on
        current_termios.c_lflag |= (ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &current_termios);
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
    int bytes_available;
    ioctl(STDIN_FILENO, FIONREAD, &bytes_available);
    if (bytes_available > 0) {
        return getchar();
    }

    return -1; // No key pressed
}
