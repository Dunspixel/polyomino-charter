// Helper Functions

#ifndef HELPER_H
#define HELPER_H

#include <stdbool.h>
#include <json-c/json.h>
#include <SDL3/SDL.h>

// General Helpers

// Return greater of two integers
int max(int a, int b);

// Get SDL_Color from int (parsed from RRGGBB format)
SDL_Color get_colour(unsigned int colour);

// Rotation System Helpers

// Parse a colour integer from a hex code in RRGGBB format
unsigned int parse_hex(json_object* obj, char* key, unsigned int def);

// Returns true if any rotation state defines a clockwise offset
bool include_cw();

// Returns true if any rotation state defines a counter-clockwise offset
bool include_ccw();

// Returns true if any rotation state defines a 90-degree offset
bool include_90();

// Returns true if any rotation state defines a 180-degree offset
bool include_180();

// Get next state for CW rotation
int next_state_cw(int i);

// Get next state for CCW rotation
int next_state_ccw(int i);

// Get next state for 180 rotation
int next_state_180(int i);

// Image Helpers

// Calculate width of 90-degree offset chart, excluding margin
void calc_chart90_width();

// Calculate height of 90-degree offset chart, excluding margin
void calc_chart90_height();

// Calculate width of 180-degree offset chart, excluding margin
void calc_chart180_width();

// Calculate height of 180-degree offset chart, excluding margin
void calc_chart180_height();

// Get the x position of a playfield
// If inc_padding is true, get top-left pixel of top-left space, else get left frame
int playfield_x(int rotation, int offset, bool inc_padding);

// Get the y position of a playfield (top-left pixel of top-left space)
int playfield_y(int state, int rotation);

// Get the x position of a playfield (top-left pixel of 0,0 space)
int playfield_centre_x(int rotation, int offset);

// Get the y position of a playfield (top-left pixel of 0,0 space)
int playfield_centre_y(int state, int rotation);

// Get amount to advance y when moving to next 90-degree state
int next_state_y_advance_90();

// Get amount to advance y when moving to next 180-degree state
int next_state_y_advance_180();

// Return true if "hidden" contains current playfield
bool playfield_hidden(int state, int rotation, int offset);

#endif
