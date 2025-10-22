/*
 * pattern_ascii.c - Pure ASCII mathematical visualization implementation
 */

#include "pattern_ascii.h"
#include "../terminal.h"
#include <math.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/*
 * ASCII density characters from darkest to lightest.
 * Each character represents a different intensity level.
 */
static const char *density_chars = " .'`^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
static const int num_chars = 69;

/*
 * compute_intensity - Compute mathematical intensity at coordinates
 *
 * Combines multiple wave functions and creates interference patterns.
 * Uses different mathematical transformations:
 * - Wave interference (similar to plasma but mapped to intensity)
 * - Circular waves emanating from center
 * - Spiraling patterns
 * - Mandelbrot-esque iterative patterns
 */
static double compute_intensity(int x, int y, double time, int width, int height)
{
	double intensity = 0.0;
	double nx, ny;
	double dist, angle;

	/* Normalize coordinates */
	nx = (double)(x - width / 2) / (width / 4);
	ny = (double)(y - height / 2) / (height / 4);

	dist = sqrt(nx * nx + ny * ny);
	angle = atan2(ny, nx);

	/* Circular waves from center */
	intensity += sin(dist * 4.0 - time * 2.0);

	/* Rotating spiral pattern */
	intensity += sin(angle * 3.0 + time);

	/* Interference pattern */
	intensity += sin(nx * 5.0 + time) * sin(ny * 5.0 + time * 1.2);

	/* Radial segments */
	intensity += sin(angle * 8.0 + dist * 3.0 - time);

	/* Pulsing effect */
	intensity += sin(time * 0.5) * cos(dist * 2.0);

	/* Add some noise/texture */
	intensity += 0.3 * sin(nx * 20.0) * sin(ny * 20.0);

	return intensity;
}

/*
 * intensity_to_char - Map intensity value to ASCII character
 *
 * Maps a continuous intensity value to an ASCII character from
 * the density array. Higher intensity = more dense character.
 */
static char intensity_to_char(double intensity)
{
	int index;
	double normalized;

	/* Normalize to [0, 1] */
	normalized = (sin(intensity) + 1.0) / 2.0;

	/* Map to character index */
	index = (int)(normalized * (num_chars - 1));

	if (index < 0)
		index = 0;
	if (index >= num_chars)
		index = num_chars - 1;

	return density_chars[index];
}

void ascii_init(void *state)
{
	struct ascii_state *as = (struct ascii_state *)state;

	as->time = 0.0;
	as->time_scale = 0.08;
	as->pattern_mode = 0;
}

void ascii_update(void *state, struct term_size *term_size)
{
	struct ascii_state *as = (struct ascii_state *)state;

	(void)term_size; /* Unused */

	as->time += as->time_scale;

	/* Slightly vary the animation speed */
	as->time_scale = 0.08 + 0.03 * sin(as->time * 0.05);
}

void ascii_render(void *state, struct term_size *term_size)
{
	struct ascii_state *as = (struct ascii_state *)state;
	int x, y;
	double intensity;
	char c;
	char *buffer;
	int buf_size, buf_pos;

	/*
	 * Optimization: Render entire frame to buffer first,
	 * then write in larger chunks to reduce system calls.
	 */
	buf_size = term_size->rows * term_size->cols * 20; /* Generous size */
	buffer = malloc(buf_size);
	if (!buffer)
		return;

	buf_pos = 0;

	/* Clear screen once at start */
	buf_pos += snprintf(buffer + buf_pos, buf_size - buf_pos, "\x1b[2J");

	for (y = 1; y <= term_size->rows; y++) {
		/* Move to start of line */
		buf_pos += snprintf(buffer + buf_pos, buf_size - buf_pos,
				    "\x1b[%d;1H", y);

		for (x = 1; x <= term_size->cols; x++) {
			intensity = compute_intensity(x, y, as->time,
						      term_size->cols,
						      term_size->rows);
			c = intensity_to_char(intensity);

			/* Add character to buffer */
			if (buf_pos < buf_size - 1) {
				buffer[buf_pos++] = c;
			}
		}
	}

	/* Write entire frame in one go */
	write(STDOUT_FILENO, buffer, buf_pos);
	free(buffer);
	fflush(stdout);
}

void ascii_cleanup(void *state)
{
	(void)state; /* No cleanup needed */
}
