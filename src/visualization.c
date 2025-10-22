/*
 * visualization.c - Dynamic visualization implementation
 */

#include "visualization.h"
#include "terminal.h"
#include <math.h>
#include <stdio.h>
#include <unistd.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Character to use for drawing (Unicode block for density) */
#define DRAW_CHAR "█"

/*
 * viz_init - Initialize visualization state
 */
void viz_init(struct viz_state *state)
{
	state->time = 0.0;
	state->time_scale = 0.05;  /* Controls animation speed */
	state->width = 80;
	state->height = 24;
	state->frame_count = 0;
}

/*
 * viz_update - Update visualization state for next frame
 */
void viz_update(struct viz_state *state, struct term_size *term_size)
{
	state->time += state->time_scale;
	state->width = term_size->cols;
	state->height = term_size->rows;
	state->frame_count++;

	/* Vary the time scale slightly for more organic movement */
	state->time_scale = 0.05 + 0.02 * sin(state->time * 0.1);
}

/*
 * viz_compute_plasma - Compute plasma value at given coordinates
 *
 * This function implements a classic plasma effect using wave interference.
 * It combines multiple sine waves with different frequencies and phases:
 *
 * 1. Horizontal wave: varies with x position
 * 2. Vertical wave: varies with y position
 * 3. Diagonal wave: varies with x+y (creates diagonal patterns)
 * 4. Radial wave: varies with distance from center (creates circular patterns)
 * 5. Additional waves for complexity and organic movement
 *
 * The interference of these waves creates the characteristic plasma look.
 */
double viz_compute_plasma(int x, int y, double time, int width, int height)
{
	double value = 0.0;
	double nx, ny;  /* Normalized coordinates */

	/* Normalize coordinates to [-1, 1] range centered at origin */
	nx = (double)(x - width / 2) / (width / 2);
	ny = (double)(y - height / 2) / (height / 2);

	/* Wave 1: Horizontal wave pattern */
	value += sin(nx * 3.0 + time);

	/* Wave 2: Vertical wave pattern */
	value += sin(ny * 4.0 + time * 1.3);

	/* Wave 3: Diagonal wave (creates diagonal stripes) */
	value += sin((nx + ny) * 5.0 + time * 0.8);

	/* Wave 4: Radial wave from center (creates concentric circles) */
	value += sin(sqrt(nx * nx + ny * ny) * 8.0 - time * 2.0);

	/* Wave 5: Another diagonal in opposite direction */
	value += sin((nx - ny) * 4.0 + time * 1.5);

	/* Wave 6: Complex interference pattern */
	value += sin(nx * ny * 10.0 + time);

	/* Wave 7: Spiral-like component */
	value += sin(atan2(ny, nx) * 3.0 + sqrt(nx * nx + ny * ny) * 5.0 - time);

	return value;
}

/*
 * viz_value_to_rgb - Convert plasma value to RGB color
 *
 * Maps the continuous plasma value to RGB using shifted sine waves.
 * This creates smooth color transitions through the spectrum.
 * Each color component (R, G, B) uses a sine wave offset by
 * 120 degrees (2π/3) to create complementary color cycling.
 */
void viz_value_to_rgb(double value, int *r, int *g, int *b)
{
	double normalized;

	/* Normalize value to [0, 1] range using sine */
	normalized = (sin(value) + 1.0) / 2.0;

	/* Create color cycling with phase offsets */
	*r = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0));
	*g = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0 + 2.0 * M_PI / 3.0));
	*b = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0 + 4.0 * M_PI / 3.0));

	/* Clamp values to valid range */
	if (*r < 0) *r = 0;
	if (*r > 255) *r = 255;
	if (*g < 0) *g = 0;
	if (*g > 255) *g = 255;
	if (*b < 0) *b = 0;
	if (*b > 255) *b = 255;
}

/*
 * viz_render - Render current frame to terminal
 *
 * This function renders the plasma effect by:
 * 1. Moving cursor to each position
 * 2. Computing plasma value at that position
 * 3. Converting to RGB color
 * 4. Setting the terminal color
 * 5. Drawing a colored block character
 *
 * Note: We use write() instead of printf() for better performance
 * and to avoid buffering issues in raw terminal mode.
 */
void viz_render(struct viz_state *state)
{
	int x, y;
	double plasma_value;
	int r, g, b;

	for (y = 1; y <= state->height; y++) {
		for (x = 1; x <= state->width; x++) {
			/* Compute plasma effect value at this position */
			plasma_value = viz_compute_plasma(x, y, state->time,
							  state->width, state->height);

			/* Convert to RGB color */
			viz_value_to_rgb(plasma_value, &r, &g, &b);

			/* Set color and draw character */
			terminal_set_rgb(r, g, b);
			terminal_move_cursor(y, x);
			write(STDOUT_FILENO, DRAW_CHAR, sizeof(DRAW_CHAR) - 1);
		}
	}

	/* Flush output to ensure smooth rendering */
	fflush(stdout);
}
