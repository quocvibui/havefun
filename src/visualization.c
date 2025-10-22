/*
 * visualization.c - Pattern manager implementation
 */

#include "visualization.h"
#include "patterns/pattern_plasma.h"
#include "patterns/pattern_ascii.h"
#include "patterns/pattern_rain.h"
#include <stdlib.h>
#include <string.h>

/*
 * Pattern information table
 */
struct pattern_info {
	const char *name;
	const char *description;
	size_t state_size;
	struct pattern_ops ops;
};

/*
 * Registry of all available patterns
 */
static const struct pattern_info pattern_registry[PATTERN_COUNT] = {
	[PATTERN_PLASMA] = {
		.name = "plasma",
		.description = "Colorful wave interference with RGB gradients",
		.state_size = sizeof(struct plasma_state),
		.ops = {
			.init = plasma_init,
			.update = plasma_update,
			.render = plasma_render,
			.cleanup = plasma_cleanup,
		},
	},
	[PATTERN_ASCII] = {
		.name = "ascii",
		.description = "Pure ASCII mathematical visualization",
		.state_size = sizeof(struct ascii_state),
		.ops = {
			.init = ascii_init,
			.update = ascii_update,
			.render = ascii_render,
			.cleanup = ascii_cleanup,
		},
	},
	[PATTERN_RAIN] = {
		.name = "rain",
		.description = "Matrix-style digital rain effect",
		.state_size = sizeof(struct rain_state),
		.ops = {
			.init = rain_init,
			.update = rain_update,
			.render = rain_render,
			.cleanup = rain_cleanup,
		},
	},
};

int viz_init(struct viz_state *state, enum pattern_type pattern)
{
	const struct pattern_info *info;

	if (pattern < 0 || pattern >= PATTERN_COUNT)
		return -1;

	info = &pattern_registry[pattern];

	/* Allocate pattern-specific state */
	state->pattern_state = malloc(info->state_size);
	if (!state->pattern_state)
		return -1;

	memset(state->pattern_state, 0, info->state_size);

	/* Set up pattern operations and metadata */
	state->current_pattern = pattern;
	state->ops = info->ops;
	state->frame_count = 0;

	/* Initialize pattern */
	if (state->ops.init)
		state->ops.init(state->pattern_state);

	return 0;
}

void viz_update(struct viz_state *state, struct term_size *term_size)
{
	state->frame_count++;

	if (state->ops.update)
		state->ops.update(state->pattern_state, term_size);
}

void viz_render(struct viz_state *state, struct term_size *term_size)
{
	if (state->ops.render)
		state->ops.render(state->pattern_state, term_size);
}

void viz_cleanup(struct viz_state *state)
{
	if (state->ops.cleanup)
		state->ops.cleanup(state->pattern_state);

	if (state->pattern_state) {
		free(state->pattern_state);
		state->pattern_state = NULL;
	}
}

const char *viz_get_pattern_name(enum pattern_type pattern)
{
	if (pattern < 0 || pattern >= PATTERN_COUNT)
		return "unknown";

	return pattern_registry[pattern].name;
}

const char *viz_get_pattern_description(enum pattern_type pattern)
{
	if (pattern < 0 || pattern >= PATTERN_COUNT)
		return "Unknown pattern";

	return pattern_registry[pattern].description;
}
