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
 * @file key_sampling.h
 * @brief Terminal raw mode and non-blocking keyboard sampling
 *
 * This module lets the game loop poll the keyboard without ever blocking,
 * so the snake keeps moving whether or not a key is pressed.
 *
 * Typical usage:
 * @code
 * initialize_terminal();
 * while (playing) {
 *     int key = read_key();   // -1 when no key is waiting
 *     if (key >= 0) {
 *         // handle key
 *     }
 *     // update and render the game
 * }
 * restore_terminal();
 * @endcode
 *
 * @note Works on Linux, macOS and Windows. The platform is selected at
 *       compile time inside key_sampling.c: POSIX @c termios and the
 *       @c FIONREAD ioctl on Linux and macOS, the Win32 console API and
 *       @c conio.h on Windows. Code using this header needs no
 *       platform-specific directive.
 * @note The terminal state is global: only one initialization is active at
 *       a time, and calling initialize_terminal() twice has no extra effect.
 */

#ifndef KEY_SAMPLING_H
#define KEY_SAMPLING_H

/**
 * @brief Switch the terminal to raw input mode
 *
 * Disables line buffering and echo on standard input, so each keypress is
 * available immediately, without waiting for Enter, and is not printed on
 * screen. Keys typed before the call are discarded. The original settings
 * are saved so restore_terminal() can put them back exactly.
 *
 * On Windows, also enables ANSI/VT100 sequence processing on the console
 * output, which the game relies on for rendering.
 *
 * Must be called before read_key(). Calling it again while the terminal is
 * already initialized does nothing.
 *
 * @see restore_terminal()
 */
void initialize_terminal();

/**
 * @brief Restore the terminal to its normal input mode
 *
 * Puts back the terminal settings saved by initialize_terminal(), which
 * re-enables line buffering and echo. Must be called before the program exits, otherwise
 * the user's shell is left without echo. Does nothing if the terminal is
 * not initialized.
 *
 * @see initialize_terminal()
 */
void restore_terminal();

/**
 * @brief Sample the keyboard without blocking
 *
 * Checks whether a key is waiting on standard input. If so, reads and
 * returns a single byte; otherwise returns immediately.
 *
 * Keys that produce several bytes are returned one byte per call. Their
 * encoding depends on the platform: on Linux and macOS, arrow keys send an
 * escape sequence like @c "\033[A", so the first call returns 27 (ESC); on
 * Windows, they send a 0 or 224 prefix followed by a scan code.
 *
 * @return The byte read (0 to 255) when a key is waiting,
 *         -1 when no key is waiting,
 *         -2 when initialize_terminal() has not been called.
 */
int read_key();

#endif
