/*
 * terminal.c - Terminal control implementation
 */

#include "terminal.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

static struct termios orig_termios;
static int terminal_initialized = 0;

/*
 * terminal_init - Initialize terminal in raw mode
 */
int terminal_init(void)
{
	struct termios raw;

	if (!isatty(STDIN_FILENO))
		return -1;

	if (tcgetattr(STDIN_FILENO, &orig_termios) == -1)
		return -1;

	raw = orig_termios;

	/* Input flags: no break, no CR to NL, no parity check, no strip char,
	 * no start/stop output control */
	raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);

	/* Output flags: disable post processing */
	raw.c_oflag &= ~(OPOST);

	/* Control flags: set 8 bit chars */
	raw.c_cflag |= (CS8);

	/* Local flags: echoing off, canonical off, no extended functions,
	 * no signal chars (^Z,^C) */
	raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);

	/* Control chars: set return condition: min number of bytes and timer */
	raw.c_cc[VMIN] = 0;  /* Return each byte, or zero for timeout */
	raw.c_cc[VTIME] = 1; /* 100 ms timeout (1 decisecond) */

	if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1)
		return -1;

	terminal_initialized = 1;
	return 0;
}

/*
 * terminal_restore - Restore terminal to original state
 */
void terminal_restore(void)
{
	if (terminal_initialized) {
		tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
		terminal_show_cursor();
		terminal_reset_color();
		printf("\n");
		fflush(stdout);
	}
}

/*
 * terminal_get_size - Get current terminal dimensions
 */
int terminal_get_size(struct term_size *size)
{
	struct winsize ws;

	if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0)
		return -1;

	size->rows = ws.ws_row;
	size->cols = ws.ws_col;
	return 0;
}

/*
 * terminal_clear - Clear the entire screen
 */
void terminal_clear(void)
{
	/* Clear screen and move cursor to home position */
	write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7);
}

/*
 * terminal_hide_cursor - Hide the terminal cursor
 */
void terminal_hide_cursor(void)
{
	write(STDOUT_FILENO, "\x1b[?25l", 6);
}

/*
 * terminal_show_cursor - Show the terminal cursor
 */
void terminal_show_cursor(void)
{
	write(STDOUT_FILENO, "\x1b[?25h", 6);
}

/*
 * terminal_move_cursor - Move cursor to specific position
 */
void terminal_move_cursor(int row, int col)
{
	char buf[32];
	int len;

	len = snprintf(buf, sizeof(buf), "\x1b[%d;%dH", row, col);
	write(STDOUT_FILENO, buf, len);
}

/*
 * terminal_set_color - Set foreground color using 256-color mode
 */
void terminal_set_color(int color)
{
	char buf[32];
	int len;

	len = snprintf(buf, sizeof(buf), "\x1b[38;5;%dm", color);
	write(STDOUT_FILENO, buf, len);
}

/*
 * terminal_set_rgb - Set foreground color using RGB values
 */
void terminal_set_rgb(int r, int g, int b)
{
	char buf[32];
	int len;

	len = snprintf(buf, sizeof(buf), "\x1b[38;2;%d;%d;%dm", r, g, b);
	write(STDOUT_FILENO, buf, len);
}

/*
 * terminal_reset_color - Reset terminal color to default
 */
void terminal_reset_color(void)
{
	write(STDOUT_FILENO, "\x1b[0m", 4);
}
