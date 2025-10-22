/*
 * pattern_plasma.h - Plasma wave interference pattern
 *
 * A colorful plasma effect using wave interference from multiple
 * sine waves at different frequencies. Creates organic, flowing
 * patterns with smooth RGB color transitions.
 */

#ifndef PATTERN_PLASMA_H
#define PATTERN_PLASMA_H

#include "../terminal.h"

/*
 * Plasma pattern state
 */
struct plasma_state {
	double time;
	double time_scale;
};

/*
 * plasma_init - Initialize plasma pattern state
 * @state: Pointer to pattern-specific state (cast to plasma_state)
 */
void plasma_init(void *state);

/*
 * plasma_update - Update plasma pattern for next frame
 * @state: Pointer to plasma_state
 * @term_size: Current terminal dimensions
 */
void plasma_update(void *state, struct term_size *term_size);

/*
 * plasma_render - Render plasma pattern to terminal
 * @state: Pointer to plasma_state
 * @term_size: Terminal dimensions
 */
void plasma_render(void *state, struct term_size *term_size);

/*
 * plasma_cleanup - Clean up plasma pattern resources
 * @state: Pointer to plasma_state
 */
void plasma_cleanup(void *state);

#endif /* PATTERN_PLASMA_H */
