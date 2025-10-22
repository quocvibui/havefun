/*
 * main.c - HaveFun: Dynamic Terminal Visualization
 *
 * A never-ending, mathematically interesting terminal visualization
 * with multiple pattern options including plasma waves, ASCII art,
 * and digital rain effects.
 *
 * Press 'q' or Ctrl+C to quit.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include "terminal.h"
#include "visualization.h"

#define PROGRAM_NAME "havefun"
#define VERSION "1.0.0"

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
 * print_usage - Display usage information
 * @program: Program name (argv[0])
 */
static void print_usage(const char *program)
{
	int i;

	printf("Usage: %s [OPTIONS]\n\n", program);
	printf("A mesmerizing terminal visualization with mathematically interesting patterns.\n\n");
	printf("Options:\n");
	printf("  -h           Show this help message and exit\n");
	printf("  -l           List all available patterns\n");
	printf("  -p PATTERN   Select pattern to display (default: plasma)\n");
	printf("  -v           Show version information\n\n");
	printf("Available patterns:\n");

	for (i = 0; i < PATTERN_COUNT; i++) {
		printf("  %-10s %s\n",
		       viz_get_pattern_name(i),
		       viz_get_pattern_description(i));
	}

	printf("\nControls:\n");
	printf("  q            Quit the visualization\n");
	printf("  Ctrl+C       Quit the visualization\n\n");
	printf("Examples:\n");
	printf("  %s              # Run with default plasma pattern\n", program);
	printf("  %s -p rain      # Run with rain effect\n", program);
	printf("  %s -p ascii     # Run with ASCII visualization\n\n", program);
}

/*
 * print_version - Display version information
 */
static void print_version(void)
{
	printf("%s version %s\n", PROGRAM_NAME, VERSION);
	printf("A dynamic terminal visualization tool.\n");
}

/*
 * parse_pattern - Parse pattern name from string
 * @pattern_name: String name of pattern
 *
 * Return: Pattern enum value, or -1 if not found
 */
static int parse_pattern(const char *pattern_name)
{
	int i;

	for (i = 0; i < PATTERN_COUNT; i++) {
		if (strcmp(pattern_name, viz_get_pattern_name(i)) == 0)
			return i;
	}

	return -1;
}

/*
 * list_patterns - List all available patterns with descriptions
 */
static void list_patterns(void)
{
	int i;

	printf("Available patterns:\n\n");

	for (i = 0; i < PATTERN_COUNT; i++) {
		printf("  %s\n", viz_get_pattern_name(i));
		printf("    %s\n\n", viz_get_pattern_description(i));
	}
}

/*
 * main - Entry point for HaveFun visualization
 *
 * Main program loop:
 * 1. Parse command-line arguments
 * 2. Initialize terminal and visualization
 * 3. Loop forever (until quit):
 *    a. Get current terminal size
 *    b. Update visualization state
 *    c. Render frame
 *    d. Check for user input
 *    e. Sleep to control frame rate
 * 4. Clean up and restore terminal
 */
int main(int argc, char **argv)
{
	struct viz_state state;
	struct term_size term_size;
	struct timespec sleep_time;
	enum pattern_type selected_pattern = PATTERN_PLASMA;
	int opt;
	int pattern_id;

	/* Parse command-line options */
	while ((opt = getopt(argc, argv, "hlp:v")) != -1) {
		switch (opt) {
		case 'h':
			print_usage(argv[0]);
			return 0;
		case 'l':
			list_patterns();
			return 0;
		case 'p':
			pattern_id = parse_pattern(optarg);
			if (pattern_id == -1) {
				fprintf(stderr, "Error: Unknown pattern '%s'\n", optarg);
				fprintf(stderr, "Use '%s -l' to list available patterns.\n",
					argv[0]);
				return 1;
			}
			selected_pattern = (enum pattern_type)pattern_id;
			break;
		case 'v':
			print_version();
			return 0;
		default:
			print_usage(argv[0]);
			return 1;
		}
	}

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

	/* Initialize visualization with selected pattern */
	if (viz_init(&state, selected_pattern) == -1) {
		terminal_restore();
		fprintf(stderr, "Error: Failed to initialize visualization\n");
		return 1;
	}

	/* Hide cursor and clear screen */
	terminal_hide_cursor();
	terminal_clear();

	/* Main animation loop */
	while (keep_running) {
		/* Get current terminal size (handles resizes) */
		if (terminal_get_size(&term_size) == -1) {
			/* Keep previous size if ioctl fails */
			continue;
		}

		/* Update state for next frame */
		viz_update(&state, &term_size);

		/* Render the frame */
		viz_render(&state, &term_size);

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
	viz_cleanup(&state);
	terminal_restore();

	printf("Thanks for having fun! Generated %d frames using '%s' pattern.\n",
	       state.frame_count, viz_get_pattern_name(selected_pattern));

	return 0;
}
