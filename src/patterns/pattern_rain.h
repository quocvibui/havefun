/*
 * pattern_rain.h - Matrix-style digital rain effect
 *
 * Creates a falling character effect reminiscent of "The Matrix".
 * Characters fall down the screen in columns with varying speeds
 * and intensities. Each column has independent falling "drops"
 * with glowing trails that fade over time.
 */

#ifndef PATTERN_RAIN_H
#define PATTERN_RAIN_H

#include "../terminal.h"

/*
 * Rain drop structure - represents one falling character stream
 */
struct rain_drop {
	int col;           /* Column position */
	int head;          /* Head position (y coordinate) */
	int length;        /* Trail length */
	int speed;         /* Fall speed (frames per move) */
	int speed_counter; /* Counter for speed timing */
	int active;        /* Is this drop currently falling? */
};

/*
 * Rain pattern state
 */
struct rain_state {
	struct rain_drop *drops;  /* Array of rain drops */
	int num_drops;            /* Number of active drops */
	int max_drops;            /* Maximum number of drops */
	char *char_buffer;        /* Character choices for rain */
	int buffer_size;          /* Size of character buffer */
	int frame_count;          /* Frame counter */
	int width;                /* Last known width */
	int height;               /* Last known height */
};

/*
 * rain_init - Initialize rain pattern state
 * @state: Pointer to pattern-specific state (cast to rain_state)
 */
void rain_init(void *state);

/*
 * rain_update - Update rain pattern for next frame
 * @state: Pointer to rain_state
 * @term_size: Current terminal dimensions
 */
void rain_update(void *state, struct term_size *term_size);

/*
 * rain_render - Render rain pattern to terminal
 * @state: Pointer to rain_state
 * @term_size: Terminal dimensions
 */
void rain_render(void *state, struct term_size *term_size);

/*
 * rain_cleanup - Clean up rain pattern resources
 * @state: Pointer to rain_state
 */
void rain_cleanup(void *state);

#endif /* PATTERN_RAIN_H */
