// Rotation System Data and Initialisation

// There's a lot more here than you might think.
// The variety of rotation systems is truly wonderful!

#ifndef SYSTEM_H
#define SYSTEM_H

#define BOUND_ARRAY_LEN 4
#define OFFSET_ARRAY_LEN 2
#define EXTRA_ARRAY_LEN 3
#define FIELD_ARRAY_LEN 3

#include <stdbool.h>
#include <json-c/json.h>

extern const unsigned int DEFAULT_BG;
extern const unsigned int DEFAULT_FRAME;
extern const unsigned int DEFAULT_TEXT;
extern const unsigned int DEFAULT_FIELD;
extern const unsigned int DEFAULT_BLOCK;
extern const unsigned int DEFAULT_GHOST;
extern const unsigned int DEFAULT_CENTRE;
extern const unsigned int DEFAULT_COVER;

enum bound_idx
{
	BOUND_MIN_X = 0,
	BOUND_MAX_X = 1,
	BOUND_MIN_Y = 2,
	BOUND_MAX_Y = 3
};

enum rotation_type
{
	ROTATION_CW = 0,
	ROTATION_CCW = 1,
	ROTATION_180 = 2
};

// Piece rotation offset, or position relative to rotation centre
struct offset
{
	int x;
	int y;
};

// Offsets for one rotation or piece block set
struct offlist
{
	struct offset* offsets;
	int length;
};

// Extra "block" to be displayed alongside piece blocks
struct extra
{
	int x;
	int y;

	// Index to use from colours_extra
	int colour_idx;
};

// Extra block list
struct exlist
{
	struct extra* offsets;
	int length;
};

// Index for identifying an individual playfield
struct playfield_idx
{
	// State index
	int state;

	// Type of rotation (see enum rotation_type)
	int rotation;

	// Offset index - Index 0 is basic rotation (or Kick 1 if no basic)
	// Index -1 is the state column
	int offset;
};

// Piece rotation state - can also represent a conditional table for state-agnostic rotations
struct rotation_state
{
	// Text to display under state
	char label;

	// Blocks comprising the piece
	struct offlist blocks;

	// Blocks not comprising the piece
	// Examples: aqrs-o (kick conditions), nuketris-o (in-game state indicator),
	// polyform-o (kick corners)
	struct exlist extras;

	// Clockwise rotation offsets
	struct offlist rotate_cw;

	// Counter-clockwise rotation offsets
	struct offlist rotate_ccw;

	// 180-degree rotation offsets
	struct offlist rotate_180;

	// If true, hide this state for 90-degree rotation (e.g. aqrs-o)
	bool hide_90;

	// If true, hide this state for 180-degree rotation (e.g. aqrs-o)
	bool hide_180;
};

// Main rotation system structure, mapped directly from a JSON file (except errors)
// This represents the rotation system for a single polyomino
// Please see the presets directory for examples
struct rotation_system
{
	// If true, outline space (0, 0) to indicate rotation centre (default true)
	bool show_centre;

	// If true, offset 0 is "BASIC", else offset 0 is "KICK 1" (default true)
	// This should be false if an offset is applied unconditionally (e.g. stardust-o)
	bool show_basic;

	// If true, display next state on rotation, else only apply offset (default true)
	// This should be false for state-agnostic rotations (e.g. aqrs-o, ocular-o, stardust-o)
	bool state_dependent;

	// Include "extra" blocks when rendering n offsets
	// If 0, only display extra blocks in state column
	// Examples: polyform-o (1), nuketris-o (12)
	int extend_extra;

	// Background colour (default #AE96E4)
	unsigned int colour_bg;

	// Chart frame colour (default #000000)
	unsigned int colour_frame;

	// Text colour for state labels and headings (default #000000)
	unsigned int colour_text;

	// Playfield empty space colour (default #FFFFFF)
	unsigned int colour_field;

	// Block colour for states and destination postions (default #808080)
	unsigned int colour_block;

	// Block colour for previous positions (default #404040)
	unsigned int colour_ghost;

	// Rotation centre indicator colour (default #000000)
	unsigned int colour_centre;

	// Cover colour (default #000000, renders at 25% opacity)
	unsigned int colour_cover;

	// List of colours for "extra" blocks (each defaults to #000000 if parse fails)
	unsigned int* colours_extra;
	int ncolours_extra;

	// Playfield size for 90-degree chart (required if any state has rotate_cw or rotate_ccw)
	int bounds_90[BOUND_ARRAY_LEN];

	// Playfield size for 180-degree chart (required if any state has rotate_180)
	int bounds_180[BOUND_ARRAY_LEN];

	// Rotation state list (required, must have at least one element)
	struct rotation_state* states;
	int nstates;

	// Number of states to display in 90-degree chart
	int states_show_90;

	// Number of states to display in 180-degree chart
	int states_show_180;

	// Playfields to darken with a translucent cover
	struct playfield_idx* covered;
	int ncovered;

	// Playfields to skip rendering
	struct playfield_idx* hidden;
	int nhidden;

	// If > 0, do not attempt to render the chart
	int errors;
};

typedef struct offset offset;
typedef struct offlist offlist;
typedef struct extra extra;
typedef struct exlist exlist;
typedef struct playfield_idx playfield_idx;
typedef struct colour_list colour_list;
typedef struct rotation_state rotation_state;
typedef struct rotation_system rotation_system;

// Main JSON object containing rotation system data
extern json_object* json_root;

// Global Rotation System object
extern struct rotation_system rs;

// Parse the global rotation_system object from JSON
void parse_system();

// Free memory used by the rotation system
void free_system();

#endif
