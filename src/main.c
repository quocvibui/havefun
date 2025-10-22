/*
 * main.c - HaveFun: Dynamic Terminal Visualization
 *
 * A never-ending, mathematically interesting terminal visualization
 * using plasma effects and wave interference patterns.
 *
 * Press 'q' or Ctrl+C to quit.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include "terminal.h"
#include "visualization.h"

/* Global flag for clean shutdown */
static volatile sig_atomic_t keep_running = 1;

/*
 * signal_handler - Handle interrupt signals for clean exit
 * @signo: Signal number
 *
 * Sets the keep_running flag to 0 when SIGINT (Ctrl+C) or
 * SIGTERM is received, allowing for graceful shutdown.
 */
static void signal_handler(int signo)
{
	(void)signo;  /* Unused parameter */
	keep_running = 0;
}

/*
 * setup_signal_handlers - Register signal handlers
 *
 * Sets up handlers for SIGINT and SIGTERM to allow clean exit.
 */
static void setup_signal_handlers(void)
{
	struct sigaction sa;

	sa.sa_handler = signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGTERM, &sa, NULL);
}

/*
 * check_user_input - Check for user quit command
 *
 * Reads any pending input from stdin and checks if the user
 * pressed 'q' to quit. Non-blocking due to raw terminal mode.
 *
 * Return: 1 if user wants to quit, 0 otherwise
 */
static int check_user_input(void)
{
	char c;
	ssize_t n;

	n = read(STDIN_FILENO, &c, 1);
	if (n == 1 && (c == 'q' || c == 'Q'))
		return 1;

	return 0;
}

/*
 * main - Entry point for HaveFun visualization
 *
 * Main program loop:
 * 1. Initialize terminal and visualization
 * 2. Loop forever (until quit):
 *    a. Get current terminal size
 *    b. Update visualization state
 *    c. Render frame
 *    d. Check for user input
 *    e. Sleep to control frame rate
 * 3. Clean up and restore terminal
 */
int main(void)
{
	struct viz_state state;
	struct term_size term_size;
	struct timespec sleep_time;

	/* Set up frame timing: ~30 FPS = 33.3ms per frame */
	sleep_time.tv_sec = 0;
	sleep_time.tv_nsec = 33333333L;  /* 33.3 milliseconds in nanoseconds */

	/* Initialize terminal */
	if (terminal_init() == -1) {
		fprintf(stderr, "Error: Failed to initialize terminal\n");
		fprintf(stderr, "Make sure you're running in a terminal emulator.\n");
		return 1;
	}

	/* Set up signal handlers for clean exit */
	setup_signal_handlers();

	/* Get initial terminal size */
	if (terminal_get_size(&term_size) == -1) {
		terminal_restore();
		fprintf(stderr, "Error: Failed to get terminal size\n");
		return 1;
	}

	/* Initialize visualization */
	viz_init(&state);
	state.width = term_size.cols;
	state.height = term_size.rows;

	/* Hide cursor and clear screen */
	terminal_hide_cursor();
	terminal_clear();

	/* Main animation loop */
	while (keep_running) {
		/* Get current terminal size (handles resizes) */
		if (terminal_get_size(&term_size) == -1) {
			/* If we can't get size, use previous values */
			term_size.cols = state.width;
			term_size.rows = state.height;
		}

		/* Update state for next frame */
		viz_update(&state, &term_size);

		/* Render the frame */
		viz_render(&state);

		/* Check if user wants to quit */
		if (check_user_input()) {
			keep_running = 0;
			break;
		}

		/* Control frame rate */
		nanosleep(&sleep_time, NULL);
	}

	/* Clean up: restore terminal settings */
	terminal_clear();
	terminal_restore();

	printf("Thanks for having fun! Generated %d frames.\n", state.frame_count);

	return 0;
}
