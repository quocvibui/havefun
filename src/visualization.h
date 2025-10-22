/*
 * visualization.h - Pattern manager and selector
 *
 * Provides a unified interface for managing different visualization
 * patterns. Acts as a registry and coordinator for all available
 * patterns (plasma, ascii, rain, etc.).
 */

#ifndef VISUALIZATION_H
#define VISUALIZATION_H

#include "terminal.h"

/*
 * Pattern type enumeration
 */
enum pattern_type {
	PATTERN_PLASMA = 0,
	PATTERN_ASCII,
	PATTERN_RAIN,
	PATTERN_COUNT  /* Total number of patterns */
};

/*
 * Pattern function pointers
 */
struct pattern_ops {
	void (*init)(void *state);
	void (*update)(void *state, struct term_size *term_size);
	void (*render)(void *state, struct term_size *term_size);
	void (*cleanup)(void *state);
};

/*
 * Main visualization state
 */
struct viz_state {
	enum pattern_type current_pattern;  /* Active pattern */
	void *pattern_state;                /* Pattern-specific state */
	struct pattern_ops ops;             /* Pattern operations */
	int frame_count;                    /* Total frames rendered */
};

/*
 * viz_init - Initialize visualization with specific pattern
 * @state: Pointer to viz_state structure
 * @pattern: Pattern type to initialize
 *
 * Sets up the visualization manager and initializes the
 * selected pattern's state and operations.
 *
 * Return: 0 on success, -1 on failure
 */
int viz_init(struct viz_state *state, enum pattern_type pattern);

/*
 * viz_update - Update current pattern for next frame
 * @state: Pointer to viz_state
 * @term_size: Current terminal dimensions
 *
 * Delegates to the current pattern's update function.
 */
void viz_update(struct viz_state *state, struct term_size *term_size);

/*
 * viz_render - Render current pattern to terminal
 * @state: Pointer to viz_state
 * @term_size: Terminal dimensions
 *
 * Delegates to the current pattern's render function.
 */
void viz_render(struct viz_state *state, struct term_size *term_size);

/*
 * viz_cleanup - Clean up visualization resources
 * @state: Pointer to viz_state
 *
 * Cleans up pattern-specific resources and frees memory.
 */
void viz_cleanup(struct viz_state *state);

/*
 * viz_get_pattern_name - Get human-readable pattern name
 * @pattern: Pattern type
 *
 * Return: String name of the pattern
 */
const char *viz_get_pattern_name(enum pattern_type pattern);

/*
 * viz_get_pattern_description - Get pattern description
 * @pattern: Pattern type
 *
 * Return: String description of the pattern
 */
const char *viz_get_pattern_description(enum pattern_type pattern);

#endif /* VISUALIZATION_H */
