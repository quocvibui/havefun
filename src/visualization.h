/*
 * visualization.h - Dynamic visualization effects
 *
 * This module implements mathematically interesting visual patterns
 * using wave interference, plasma effects, and color gradients.
 * The visualization continuously evolves based on time and creates
 * never-ending animated patterns.
 */

#ifndef VISUALIZATION_H
#define VISUALIZATION_H

#include "terminal.h"

/*
 * Structure to hold visualization state
 */
struct viz_state {
	double time;           /* Current time value for animation */
	int width;             /* Current terminal width */
	int height;            /* Current terminal height */
	double time_scale;     /* Speed of animation */
	int frame_count;       /* Total frames rendered */
};

/*
 * viz_init - Initialize visualization state
 * @state: Pointer to viz_state structure to initialize
 *
 * Sets up initial state for the visualization engine.
 */
void viz_init(struct viz_state *state);

/*
 * viz_update - Update visualization state for next frame
 * @state: Pointer to viz_state structure
 * @term_size: Current terminal dimensions
 *
 * Updates the time and any other state variables needed for
 * the next frame of animation. Handles terminal resize events.
 */
void viz_update(struct viz_state *state, struct term_size *term_size);

/*
 * viz_render - Render current frame to terminal
 * @state: Pointer to current viz_state
 *
 * Calculates and renders the plasma/wave effect for the current frame.
 * Uses mathematical functions to create interference patterns and
 * maps them to RGB colors for display.
 */
void viz_render(struct viz_state *state);

/*
 * viz_compute_plasma - Compute plasma value at given coordinates
 * @x: X coordinate
 * @y: Y coordinate
 * @time: Current time value
 * @width: Terminal width for normalization
 * @height: Terminal height for normalization
 *
 * Computes the plasma effect value using wave interference.
 * The formula combines multiple sine waves at different frequencies
 * and phases to create organic, flowing patterns.
 *
 * Return: Plasma value in range [-4.0, 4.0] approximately
 */
double viz_compute_plasma(int x, int y, double time, int width, int height);

/*
 * viz_value_to_rgb - Convert plasma value to RGB color
 * @value: Plasma value from viz_compute_plasma
 * @r: Pointer to store red component (0-255)
 * @g: Pointer to store green component (0-255)
 * @b: Pointer to store blue component (0-255)
 *
 * Maps a continuous plasma value to smooth RGB color transitions.
 * Uses trigonometric functions offset by phase to create
 * a continuously cycling color palette.
 */
void viz_value_to_rgb(double value, int *r, int *g, int *b);

#endif /* VISUALIZATION_H */
