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
 * @brief Terminal setup and non-blocking keyboard sampling
 *
 * This module switches the terminal to raw input mode, samples the keyboard
 * without blocking, and restores the terminal to its original state.
 */

#ifndef KEY_SAMPLING_H
#define KEY_SAMPLING_H

/**
 * @brief Initialize the terminal for raw input mode
 *
 * Configures the terminal to disable canonical mode and echo,
 * allowing character-by-character input without waiting for Enter.
 */
void initialize_terminal();

/**
 * @brief Restore the terminal to its original state
 *
 * Restores terminal settings that were modified by initialize_terminal().
 * Should be called before program exit.
 */
void restore_terminal();

/**
 * @brief Read a single keypress from the terminal
 *
 * Reads keyboard input in non-blocking mode and maps arrow keys
 * to corresponding direction values.
 *
 * @return Character code or direction constant for arrow keys, -1 if no input, -2 if the terminal is not initialized
 */
int read_key();

#endif
