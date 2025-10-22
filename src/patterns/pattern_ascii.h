/*
 * pattern_ascii.h - Pure ASCII mathematical visualization
 *
 * Creates mathematically interesting patterns using only ASCII
 * characters. Uses density-based character mapping where different
 * characters represent different intensity levels. Generates patterns
 * using wave functions, fractals, and interference effects.
 */

#ifndef PATTERN_ASCII_H
#define PATTERN_ASCII_H

#include "../terminal.h"

/*
 * ASCII pattern state
 */
struct ascii_state {
	double time;
	double time_scale;
	int pattern_mode;  /* Which mathematical pattern to use */
};

/*
 * ascii_init - Initialize ASCII pattern state
 * @state: Pointer to pattern-specific state (cast to ascii_state)
 */
void ascii_init(void *state);

/*
 * ascii_update - Update ASCII pattern for next frame
 * @state: Pointer to ascii_state
 * @term_size: Current terminal dimensions
 */
void ascii_update(void *state, struct term_size *term_size);

/*
 * ascii_render - Render ASCII pattern to terminal
 * @state: Pointer to ascii_state
 * @term_size: Terminal dimensions
 */
void ascii_render(void *state, struct term_size *term_size);

/*
 * ascii_cleanup - Clean up ASCII pattern resources
 * @state: Pointer to ascii_state
 */
void ascii_cleanup(void *state);

#endif /* PATTERN_ASCII_H */
