// Chart Data and Rendering

#ifndef CHART_H
#define CHART_H

#include <stdbool.h>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "system.h"

extern const int MARGIN;
extern const int FONT_HEIGHT;
extern const int HEADER_PADDING;
extern const int FIELD_PADDING;
extern const int FIELD_LABEL_SPACE;
extern const int FIELD_NOLABEL_SPACE;
extern const int BLOCK_SIZE;
extern const int BLOCK_SPACE;
extern const int FRAME_THICKNESS;

struct chart
{
	// Window to display chart
	SDL_Window* window;

	// Renderer for window
	SDL_Renderer* renderer;

	// Font for chart headings/labels
	TTF_Font* font;

	// Overall chart image width
	int width;

	// Overall chart image height
	int height;

	// Width of 90-degree chart, excluding margins
	int width_90;

	// Height of 90-degree chart, excluding margins
	int height_90;

	// Width of 180-degree chart, excluding margins
	int width_180;

	// Height of 180-degree chart, excluding margins
	int height_180;

	// Starting X position of 90-degree chart
	int start_x_90;

	// Starting Y position of 90-degree chart
	int start_y_90;

	// Starting X position of 180-degree chart
	int start_x_180;

	// Starting Y position of 180-degree chart
	int start_y_180;

	// Ending X position of 90-degree chart
	int end_x_90;

	// Ending Y position of 90-degree chart
	int end_y_90;

	// Ending X position of 180-degree chart
	int end_x_180;

	// Ending Y position of 180-degree chart
	int end_y_180;

	// Number of playfield columns in 90-degree chart
	int columns_90;

	// Number of playfield columns in 180-degree chart
	int columns_180;

	// Column width for 90-degree chart
	int column_width_90;

	// Column width for 180-degree chart
	int column_width_180;

	// Playfield width for 90-degree chart
	int playfield_width_90;

	// Playfield height for 90-degree chart
	int playfield_height_90;

	// Playfield width for 180-degree chart
	int playfield_width_180;

	// Playfield height for 180-degree chart
	int playfield_height_180;

	// Number of rows per playfield in 90-degree chart
	int playfield_rows_90;

	// Number of columns per playfield in 90-degree chart
	int playfield_cols_90;

	// Number of rows per playfield in 180-degree chart
	int playfield_rows_180;

	// Number of columns per playfield in 180-degree chart
	int playfield_cols_180;

	// Number of horizontal margins
	int margins;

	// Space between header rows
	int header_spacing;

	// Largest number of clockwise offsets for any state
	int max_cw;

	// Largest number of counter-clockwise offsets for any state
	int max_ccw;

	// Largest number of 180-degree offsets for any state
	int max_180;

	// Whether to show labels under rotation states
	bool show_labels;
};

typedef struct chart chart;

// Global Chart object
extern struct chart ch;

// Calculate chart and image dimensions
void init_dimensions();

// Render chart frames
void render_frames();

// Render headings and state labels
void render_all_text();

// Render centre-aligned text at location
void render_text(char* text, int x, int y);

// Render piece icons above state columns
void render_icons();

// Render playfields and their contents
void render_playfields();

// Render translucent covers over relevant playfields
void render_covers();

// Render a single blank playfield
void render_playfield(int x, int y, int rotation);

// Render a piece's blocks
void render_blocks(offlist blocks, offset kick, SDL_Color col, int x, int y);

// Render a piece, including extra blocks and rotation centre
void render_piece(offlist blocks, exlist extras, offset kick, int x, int y);

#endif
