/*
 * pattern_rain.c - Digital rain effect implementation
 */

#include "pattern_rain.h"
#include "../terminal.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

/*
 * Character set for rain drops.
 * Mix of katakana, numbers, and symbols for Matrix-like effect.
 */
static const char *rain_chars = "ﾊﾐﾋｰｳｼﾅﾓﾆｻﾜﾂｵﾘｱﾎﾃﾏｹﾒｴｶｷﾑﾕﾗｾﾈｽﾀﾇﾍ01234567";

static int rain_chars_len = 0;

/*
 * Simple pseudo-random number generator
 * Using linear congruential generator for speed
 */
static unsigned int rand_seed = 0;

static void init_rand(void)
{
	rand_seed = (unsigned int)time(NULL);
}

static int fast_rand(void)
{
	rand_seed = rand_seed * 1103515245 + 12345;
	return (int)(rand_seed / 65536) % 32768;
}

/*
 * spawn_drop - Create a new rain drop in a column
 * @drop: Pointer to rain_drop structure to initialize
 * @col: Column to spawn in
 */
static void spawn_drop(struct rain_drop *drop, int col)
{
	drop->col = col;
	drop->head = 1;
	drop->length = 8 + (fast_rand() % 12);  /* Trail length 8-19 */
	drop->speed = 1 + (fast_rand() % 2);     /* Speed: 1-2 frames per move */
	drop->speed_counter = 0;
	drop->active = 1;
}

void rain_init(void *state)
{
	struct rain_state *rs = (struct rain_state *)state;
	int i;

	init_rand();

	rain_chars_len = strlen(rain_chars);

	rs->num_drops = 0;
	rs->max_drops = 100;  /* Maximum number of simultaneous drops */
	rs->drops = malloc(sizeof(struct rain_drop) * rs->max_drops);
	rs->frame_count = 0;
	rs->width = 80;
	rs->height = 24;

	if (!rs->drops) {
		rs->max_drops = 0;
		return;
	}

	/* Initialize all drops as inactive */
	for (i = 0; i < rs->max_drops; i++) {
		rs->drops[i].active = 0;
	}
}

void rain_update(void *state, struct term_size *term_size)
{
	struct rain_state *rs = (struct rain_state *)state;
	int i;

	rs->frame_count++;
	rs->width = term_size->cols;
	rs->height = term_size->rows;

	/* Update existing drops */
	for (i = 0; i < rs->max_drops; i++) {
		if (!rs->drops[i].active)
			continue;

		/* Update speed counter */
		rs->drops[i].speed_counter++;

		/* Move drop if speed counter reached */
		if (rs->drops[i].speed_counter >= rs->drops[i].speed) {
			rs->drops[i].head++;
			rs->drops[i].speed_counter = 0;
		}

		/* Deactivate if drop has left the screen */
		if (rs->drops[i].head - rs->drops[i].length > rs->height) {
			rs->drops[i].active = 0;
			rs->num_drops--;
		}
	}

	/*
	 * Spawn new drops randomly
	 * Probability increases with available columns
	 */
	if (rs->num_drops < rs->max_drops && (fast_rand() % 100) < 15) {
		/* Find inactive drop slot */
		for (i = 0; i < rs->max_drops; i++) {
			if (!rs->drops[i].active) {
				int col = 1 + (fast_rand() % rs->width);
				spawn_drop(&rs->drops[i], col);
				rs->num_drops++;
				break;
			}
		}
	}
}

void rain_render(void *state, struct term_size *term_size)
{
	struct rain_state *rs = (struct rain_state *)state;
	int i, y;
	int trail_start, trail_end;
	char c;
	int intensity;
	char buf[128];
	int len;

	(void)term_size; /* Use rs->width, rs->height instead */

	/*
	 * Clear screen with black background
	 * Note: We clear each frame for the rain effect
	 */
	terminal_clear();

	/* Render each active drop */
	for (i = 0; i < rs->max_drops; i++) {
		if (!rs->drops[i].active)
			continue;

		/* Calculate trail bounds */
		trail_start = rs->drops[i].head - rs->drops[i].length;
		trail_end = rs->drops[i].head;

		/* Draw the trail */
		for (y = trail_start; y <= trail_end; y++) {
			if (y < 1 || y > rs->height)
				continue;

			/* Select random character for this position */
			c = rain_chars[fast_rand() % rain_chars_len];

			/* Calculate intensity based on position in trail */
			/* Head is brightest (255), tail fades to dark (50) */
			intensity = 50 + (205 * (y - trail_start)) / rs->drops[i].length;

			/* Head of drop is white/bright green, trail is darker green */
			if (y == trail_end) {
				/* Bright head - white/light green */
				terminal_set_rgb(200, 255, 200);
			} else {
				/* Green trail with fading intensity */
				terminal_set_rgb(0, intensity, 0);
			}

			/* Position and draw character */
			len = snprintf(buf, sizeof(buf), "\x1b[%d;%dH%c",
				       y, rs->drops[i].col, c);
			write(STDOUT_FILENO, buf, len);
		}
	}

	fflush(stdout);
}

void rain_cleanup(void *state)
{
	struct rain_state *rs = (struct rain_state *)state;

	if (rs->drops) {
		free(rs->drops);
		rs->drops = NULL;
	}
}
