/*
 * pattern_plasma.c - Plasma wave interference implementation
 */

#include "pattern_plasma.h"
#include "../terminal.h"
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define DRAW_CHAR "█"

/*
 * compute_plasma - Compute plasma value at coordinates
 *
 * Combines 7 different wave functions for complex interference:
 * - Horizontal, vertical, and diagonal waves
 * - Radial waves from center
 * - Cross-interference patterns
 * - Spiral components
 */
static double compute_plasma(int x, int y, double time, int width, int height)
{
	double value = 0.0;
	double nx, ny;

	/* Normalize to [-1, 1] centered at origin */
	nx = (double)(x - width / 2) / (width / 2);
	ny = (double)(y - height / 2) / (height / 2);

	/* Wave interference pattern */
	value += sin(nx * 3.0 + time);
	value += sin(ny * 4.0 + time * 1.3);
	value += sin((nx + ny) * 5.0 + time * 0.8);
	value += sin(sqrt(nx * nx + ny * ny) * 8.0 - time * 2.0);
	value += sin((nx - ny) * 4.0 + time * 1.5);
	value += sin(nx * ny * 10.0 + time);
	value += sin(atan2(ny, nx) * 3.0 + sqrt(nx * nx + ny * ny) * 5.0 - time);

	return value;
}

/*
 * value_to_rgb - Convert plasma value to RGB color
 *
 * Uses phase-shifted sine waves for smooth color cycling.
 * Each color component is offset by 120 degrees (2π/3).
 */
static void value_to_rgb(double value, int *r, int *g, int *b)
{
	double normalized;

	normalized = (sin(value) + 1.0) / 2.0;

	*r = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0));
	*g = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0 + 2.0 * M_PI / 3.0));
	*b = (int)(127.5 + 127.5 * sin(normalized * M_PI * 2.0 + 4.0 * M_PI / 3.0));

	/* Clamp to valid range */
	if (*r < 0) *r = 0;
	if (*r > 255) *r = 255;
	if (*g < 0) *g = 0;
	if (*g > 255) *g = 255;
	if (*b < 0) *b = 0;
	if (*b > 255) *b = 255;
}

void plasma_init(void *state)
{
	struct plasma_state *ps = (struct plasma_state *)state;

	ps->time = 0.0;
	ps->time_scale = 0.05;
}

void plasma_update(void *state, struct term_size *term_size)
{
	struct plasma_state *ps = (struct plasma_state *)state;

	(void)term_size; /* Unused */

	ps->time += ps->time_scale;
	/* Vary time scale for organic movement */
	ps->time_scale = 0.05 + 0.02 * sin(ps->time * 0.1);
}

void plasma_render(void *state, struct term_size *term_size)
{
	struct plasma_state *ps = (struct plasma_state *)state;
	int x, y;
	double plasma_value;
	int r, g, b;
	int last_r = -1, last_g = -1, last_b = -1;
	char buf[128];
	int len;

	/* Optimization: Build output buffer to reduce write() calls */
	for (y = 1; y <= term_size->rows; y++) {
		for (x = 1; x <= term_size->cols; x++) {
			plasma_value = compute_plasma(x, y, ps->time,
						      term_size->cols,
						      term_size->rows);
			value_to_rgb(plasma_value, &r, &g, &b);

			/* Only update color if it changed (optimization) */
			if (r != last_r || g != last_g || b != last_b) {
				terminal_set_rgb(r, g, b);
				last_r = r;
				last_g = g;
				last_b = b;
			}

			/* Move cursor and draw in one operation */
			len = snprintf(buf, sizeof(buf), "\x1b[%d;%dH%s",
				       y, x, DRAW_CHAR);
			write(STDOUT_FILENO, buf, len);
		}
	}

	fflush(stdout);
}

void plasma_cleanup(void *state)
{
	(void)state; /* No cleanup needed */
}
