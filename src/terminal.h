/*
 * terminal.h - Terminal control and manipulation
 *
 * This module provides functions for terminal manipulation including
 * setting up raw mode, handling screen clearing, cursor control, and
 * getting terminal dimensions.
 */

#ifndef TERMINAL_H
#define TERMINAL_H

#include <sys/ioctl.h>
#include <termios.h>

/*
 * Structure to hold terminal dimensions
 */
struct term_size {
	int rows;
	int cols;
};

/*
 * terminal_init - Initialize terminal in raw mode
 *
 * Sets the terminal to raw mode (non-canonical, no echo) for
 * real-time character-by-character input without waiting for newline.
 *
 * Return: 0 on success, -1 on failure
 */
int terminal_init(void);

/*
 * terminal_restore - Restore terminal to original state
 *
 * Must be called before program exit to restore terminal settings.
 */
void terminal_restore(void);

/*
 * terminal_get_size - Get current terminal dimensions
 * @size: Pointer to term_size structure to fill
 *
 * Queries the terminal for its current width and height.
 *
 * Return: 0 on success, -1 on failure
 */
int terminal_get_size(struct term_size *size);

/*
 * terminal_clear - Clear the entire screen
 *
 * Sends ANSI escape sequence to clear screen and reset cursor.
 */
void terminal_clear(void);

/*
 * terminal_hide_cursor - Hide the terminal cursor
 */
void terminal_hide_cursor(void);

/*
 * terminal_show_cursor - Show the terminal cursor
 */
void terminal_show_cursor(void);

/*
 * terminal_move_cursor - Move cursor to specific position
 * @row: Row position (1-indexed)
 * @col: Column position (1-indexed)
 */
void terminal_move_cursor(int row, int col);

/*
 * terminal_set_color - Set foreground color using 256-color mode
 * @color: Color code (0-255)
 */
void terminal_set_color(int color);

/*
 * terminal_set_rgb - Set foreground color using RGB values
 * @r: Red component (0-255)
 * @g: Green component (0-255)
 * @b: Blue component (0-255)
 */
void terminal_set_rgb(int r, int g, int b);

/*
 * terminal_reset_color - Reset terminal color to default
 */
void terminal_reset_color(void);

#endif /* TERMINAL_H */
