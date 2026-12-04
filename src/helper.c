#include <stdio.h>
#include "../include/helper.h"
#include "../include/chart.h"
#include "../include/system.h"

int max(int a, int b)
{
	return a * (a >= b) + b * (b > a);
}

SDL_Color get_colour(unsigned int colour)
{
	return (SDL_Color)
	{
		.a = 255,
		.r = (colour >> 16) % 256,
		.g = (colour >> 8) % 256,
		.b = colour % 256,
	};
}

unsigned int parse_hex(json_object* obj, char* key, unsigned int defval)
{
	unsigned int val = defval;
	const char* hex = json_object_get_string(obj);

	int success = (hex[0] == '#')
		? sscanf(hex, "#%x", &val)
		: sscanf(hex, "%x", &val);
	
	if (!success)
	{
		printf("Error parsing hex colour %s for %s\n", hex, key);
		printf("Using default value of %06x\n", defval);
	}

	return val;
}

bool include_cw()
{
	bool val = false;

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].rotate_cw.length > 0)
		{
			val = true;
			break;
		}
	}

	return val;
}

bool include_ccw()
{
	bool val = false;

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].rotate_ccw.length > 0)
		{
			val = true;
			break;
		}
	}

	return val;
}

bool include_90()
{
	return include_cw() || include_ccw();
}

bool include_180()
{
	bool val = false;

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].rotate_180.length > 0)
		{
			val = true;
			break;
		}
	}

	return val;
}

int next_state_cw(int i)
{
	// Increment until next non-hidden state
	int next = rs.state_dependent ? (i + 1) % rs.nstates : i;

	while (rs.states[next].hide_90)
	{
		next = (next + 1) % rs.nstates;
	}

	return next;
}

int next_state_ccw(int i)
{
	// Decrement until next non-hidden state
	int next = rs.state_dependent ? (i - 1 + rs.nstates) % rs.nstates : i;

	while (rs.states[next].hide_90)
	{
		next = (next - 1 + rs.nstates) % rs.nstates;
	}

	return next;
}

int next_state_180(int i)
{
	// Add 2, then increment until next non-hidden state
	int next = rs.state_dependent ? (i + 2) % rs.nstates : i;

	while (rs.states[next].hide_180)
	{
		next = (next + 1) % rs.nstates;
	}

	return next;
}

void calc_chart90_width()
{
	ch.playfield_cols_90 = rs.bounds_90[BOUND_MAX_X] - rs.bounds_90[BOUND_MIN_X] + 1;
	ch.playfield_width_90 = ch.playfield_cols_90 * (BLOCK_SIZE + BLOCK_SPACE) - BLOCK_SPACE;
	ch.column_width_90 = ch.playfield_width_90 + FIELD_PADDING * 2 + FRAME_THICKNESS;

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].rotate_cw.length > ch.max_cw)
		{
			ch.max_cw = rs.states[i].rotate_cw.length;
		}

		if (rs.states[i].rotate_ccw.length > ch.max_ccw)
		{
			ch.max_ccw = rs.states[i].rotate_ccw.length;
		}
	}

	ch.columns_90 = ch.max_cw + ch.max_ccw + 1;
	ch.width_90 += ch.columns_90 * ch.column_width_90 + FRAME_THICKNESS;
}

void calc_chart90_height()
{
	ch.playfield_rows_90 = rs.bounds_90[BOUND_MAX_Y] - rs.bounds_90[BOUND_MIN_Y] + 1;
	ch.playfield_height_90 = ch.playfield_rows_90 * (BLOCK_SIZE + BLOCK_SPACE);

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].label != '\0')
		{
			ch.show_labels = 1;
		}
	}

	if (rs.states_show_90 == 1 || !ch.show_labels)
	{
		ch.playfield_height_90 -= BLOCK_SPACE;
	}

	ch.height_90
		= ch.playfield_height_90 * rs.states_show_90
		+ ch.header_spacing * 2
		+ FIELD_PADDING * 2
		+ FRAME_THICKNESS * 2;

	ch.height_90 += ch.show_labels
		? FONT_HEIGHT * rs.states_show_90 + FIELD_LABEL_SPACE * (rs.states_show_90 - 1)
		: FIELD_NOLABEL_SPACE * (rs.states_show_90 - 1);
}

void calc_chart180_width()
{
	ch.playfield_cols_180 = rs.bounds_180[BOUND_MAX_X] - rs.bounds_180[BOUND_MIN_X] + 1;
	ch.playfield_width_180 = ch.playfield_cols_180 * (BLOCK_SIZE + BLOCK_SPACE) - BLOCK_SPACE;
	ch.column_width_180 = ch.playfield_width_180 + FIELD_PADDING * 2 + FRAME_THICKNESS;

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].rotate_180.length > ch.max_180)
		{
			ch.max_180 = rs.states[i].rotate_180.length;
		}
	}

	ch.columns_180 = ch.max_180 + 1;
	ch.width_180 += ch.columns_180 * ch.column_width_180 + FRAME_THICKNESS;
}

void calc_chart180_height()
{
	ch.playfield_rows_180 = rs.bounds_180[BOUND_MAX_Y] - rs.bounds_180[BOUND_MIN_Y] + 1;
	ch.playfield_height_180 = ch.playfield_rows_180 * (BLOCK_SIZE + BLOCK_SPACE);

	for (int i = 0; i < rs.nstates; i++)
	{
		if (rs.states[i].label)
		{
			ch.show_labels = 1;
		}
	}

	ch.height_180
		= ch.playfield_height_180 * rs.states_show_180
		+ ch.header_spacing * 2
		+ FIELD_PADDING * 2
		+ FRAME_THICKNESS * 2;

	ch.height_180 += ch.show_labels
		? FONT_HEIGHT * rs.states_show_180 + FIELD_LABEL_SPACE * (rs.states_show_180 - 1)
		: FIELD_NOLABEL_SPACE * (rs.states_show_180 - 1);
}

int playfield_x(int rotation, int offset, bool inc_padding)
{
	int x = 0;

	// An offset index of -1 will return the state column
	switch (rotation)
	{
	case ROTATION_CW:
		x = ch.start_x_90 + ch.column_width_90 * (ch.max_ccw + offset + 1);
		break;
	case ROTATION_CCW:
		x = ch.start_x_90 + ch.column_width_90 * (ch.max_ccw - offset - 1);
		break;
	case ROTATION_180:
		x = ch.start_x_180 + ch.column_width_180 * (offset + 1);
		break;
	default:
		break;
	}
	
	if (inc_padding)
	{
		x += FIELD_PADDING + FRAME_THICKNESS;
	}

	return x;
}

int playfield_y(int state, int rotation)
{
	int y = 0;

	switch (rotation)
	{
	case ROTATION_CW:
	case ROTATION_CCW:
		y = ch.start_y_90 + ch.header_spacing * 2;

		// Add playfield y spacing * number of previous non-hidden states
		for (int i = 0; i < state; i++)
		{
			if (!rs.states[i].hide_90)
			{
				y += next_state_y_advance_90();
			}
		}

		break;
	case ROTATION_180:
		y = ch.start_y_180 + ch.header_spacing * 2;

		// Add playfield y spacing * number of previous non-hidden states
		for (int i = 0; i < state; i++)
		{
			if (!rs.states[i].hide_180)
			{
				y += next_state_y_advance_180();
			}
		}

		break;
	default:
		break;
	}
	
	y += FIELD_PADDING + FRAME_THICKNESS;

	return y;
}

int playfield_centre_x(int rotation, int offset)
{
	int bound = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MIN_X]
		: rs.bounds_90[BOUND_MIN_X];

	return playfield_x(rotation, offset, 1) - bound * (BLOCK_SIZE + BLOCK_SPACE);
}

int playfield_centre_y(int state, int rotation)
{
	int bound = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MAX_Y]
		: rs.bounds_90[BOUND_MAX_Y];

	return playfield_y(state, rotation) + bound * (BLOCK_SIZE + BLOCK_SPACE);
}

int next_state_y_advance_90()
{
	int space = ch.show_labels ? FONT_HEIGHT + FIELD_LABEL_SPACE : FIELD_NOLABEL_SPACE;
	return ch.playfield_height_90 + space;
}

int next_state_y_advance_180()
{
	int space = ch.show_labels ? FONT_HEIGHT + FIELD_LABEL_SPACE : FIELD_NOLABEL_SPACE;
	return ch.playfield_height_180 + space;
}

bool playfield_hidden(int state, int rotation, int offset)
{
	bool match_found = false;

	for (int i = 0; i < rs.nhidden; i++)
	{
		playfield_idx pf = rs.hidden[i];

		if ((state == pf.state) && (rotation == pf.rotation) && (offset == pf.offset))
		{
			match_found = true;
			break;
		}
	}

	return match_found;
}
