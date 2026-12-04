#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../include/chart.h"
#include "../include/helper.h"

const int MARGIN = 4;
const int FONT_HEIGHT = 5;
const int HEADER_PADDING = 2;
const int FIELD_PADDING = 2;
const int FIELD_LABEL_SPACE = 2;
const int FIELD_NOLABEL_SPACE = 4;
const int BLOCK_SIZE = 4;
const int BLOCK_SPACE = 1;
const int FRAME_THICKNESS = 1;

const offset ZERO_KICK = (offset) { 0, 0 };

chart ch =
{
	.window = NULL,
	.renderer = NULL,
	.font = NULL,
	.width = 0,
	.height = 0,
	.width_90 = 0,
	.height_90 = 0,
	.width_180 = 0,
	.height_180 = 0,
	.start_x_90 = 0,
	.start_y_90 = 0,
	.start_x_180 = 0,
	.start_y_180 = 0,
	.end_x_90 = 0,
	.end_y_90 = 0,
	.end_x_180 = 0,
	.end_y_180 = 0,
	.columns_90 = 0,
	.columns_180 = 0,
	.column_width_90 = 0,
	.column_width_180 = 0,
	.playfield_width_90 = 0,
	.playfield_height_90 = 0,
	.playfield_width_180 = 0,
	.playfield_height_180 = 0,
	.playfield_rows_90 = 0,
	.playfield_cols_90 = 0,
	.playfield_rows_180 = 0,
	.playfield_cols_180 = 0,
	.margins = 1,
	.header_spacing = FONT_HEIGHT + HEADER_PADDING * 2 + FRAME_THICKNESS,
	.max_cw = 0,
	.max_ccw = 0,
	.max_180 = 0,
	.show_labels = false
};

void init_dimensions()
{
	if (include_90())
	{
		calc_chart90_width();
		calc_chart90_height();
		ch.start_x_90 = MARGIN;
		ch.start_y_90 = MARGIN;
		ch.end_x_90 = ch.start_x_90 + ch.width_90 - 1;
		ch.end_y_90 = ch.start_y_90 + ch.height_90 - 1;
		ch.margins++;
	}

	if (include_180())
	{
		calc_chart180_width();
		calc_chart180_height();
		ch.start_x_180 = MARGIN;
		ch.start_y_180 = ch.height_90 + MARGIN * ch.margins;
		ch.end_x_180 = ch.start_x_180 + ch.width_180 - 1;
		ch.end_y_180 = ch.start_y_180 + ch.height_180 - 1;
		ch.margins++;
	}

	ch.width = max(ch.width_90, ch.width_180) + MARGIN * 2;
	ch.height = ch.height_90 + ch.height_180 + MARGIN * ch.margins;

	// Centre smaller chart
	if (ch.width_90 < ch.width_180)
	{
		ch.start_x_90 = ch.width / 2 - ch.width_90 / 2;
		ch.end_x_90 = ch.start_x_90 + ch.width_90 - 1;
	}
	else if (ch.width_180 < ch.width_90)
	{
		ch.start_x_180 = ch.width / 2 - ch.width_180 / 2;
		ch.end_x_180 = ch.start_x_180 + ch.width_180 - 1;
	}

	printf("Image Size: %dx%d\n", ch.width, ch.height);
}

void render_frames()
{
	SDL_Color sc = get_colour(rs.colour_frame);
	SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, sc.a);

	if (include_90())
	{
		// Border
		SDL_FRect border = { ch.start_x_90, ch.start_y_90, ch.width_90, ch.height_90 };
		SDL_RenderRect(ch.renderer, &border);
		
		// Headings
		int y = ch.start_y_90 + ch.header_spacing;

		// This is split because a polyomino will be rendered in the states column heading.
		// We don't want to draw a line through it.
		if (include_ccw())
		{
			SDL_RenderLine(ch.renderer, ch.start_x_90, y, playfield_x(ROTATION_CW, -1, 0), y);
		}

		if (include_cw())
		{
			SDL_RenderLine(ch.renderer, playfield_x(ROTATION_CW, 0, 0), y, ch.end_x_90, y);
		}

		y += ch.header_spacing;
		SDL_RenderLine(ch.renderer, ch.start_x_90, y, ch.end_x_90, y);

		// Columns
		for (int i = 0; i < ch.max_ccw; i++)
		{
			// playfield_x gets the position of the left frame. As the left frame of the final
			// CCW rotation is the already drawn left chart border, we want to subtract 1 from
			// i to get the position of the right frame.
			int x = playfield_x(ROTATION_CCW, i - 1, 0);

			// Start from below upper heading, or top border for states column
			y = ch.start_y_90 + (i > 0 ? ch.header_spacing : 0);

			SDL_RenderLine(ch.renderer, x, y, x, ch.end_y_90);
		}

		for (int i = 0; i < ch.max_cw; i++)
		{
			int x = playfield_x(ROTATION_CW, i, 0);

			// Start from below upper heading, or top border for states column
			y = ch.start_y_90 + (i > 0 ? ch.header_spacing : 0);

			SDL_RenderLine(ch.renderer, x, y, x, ch.end_y_90);
		}
	}

	if (include_180())
	{
		// Border
		SDL_FRect border = { ch.start_x_180, ch.start_y_180, ch.width_180, ch.height_180 };
		SDL_RenderRect(ch.renderer, &border);
		
		// Headings
		int y = ch.start_y_180 + ch.header_spacing;
		SDL_RenderLine(ch.renderer, playfield_x(ROTATION_180, 0, 0), y, ch.end_x_180, y);

		y += ch.header_spacing;
		SDL_RenderLine(ch.renderer, ch.start_x_180, y, ch.end_x_180, y);

		// Columns
		for (int i = 0; i < ch.max_180; i++)
		{
			int x = playfield_x(ROTATION_180, i, 0);

			// Start from below upper heading, or top border for states column
			y = ch.start_y_180 + (i > 0 ? ch.header_spacing : 0);

			SDL_RenderLine(ch.renderer, x, y, x, ch.end_y_180);
		}
	}
}

void render_all_text()
{
	if (include_90())
	{
		int x = ch.start_x_90 + ceil((double)(ch.column_width_90 * ch.max_ccw) / 2);
		int y = ch.start_y_90 + HEADER_PADDING + FRAME_THICKNESS;

		// Primary Headings (Rotation Types)
		render_text("CCW ROTATION", x, y);

		x = ch.end_x_90 - ch.column_width_90 * ch.max_cw / 2;
		render_text("CW ROTATION", x, y);

		// Secondary Headings (Kick Numbers)
		y += ch.header_spacing;

		for (int i = 0; i < ch.max_ccw; i++)
		{
			int kick = i + (rs.show_basic ? 0 : 1);
			int cx = playfield_x(ROTATION_CCW, i, 0) + ceil((double)ch.column_width_90 / 2);

			if (kick > 0)
			{
				int length = snprintf(NULL, 0, "KICK %d", kick) + 1;
				char* text = malloc(length * sizeof(char));
				snprintf(text, length, "KICK %d", kick);
				render_text(text, cx, y);
				free(text);
			}
			else
			{
				render_text("BASIC", cx, y);
			}
		}

		for (int i = 0; i < ch.max_cw; i++)
		{
			int kick = i + (rs.show_basic ? 0 : 1);
			int cx = playfield_x(ROTATION_CW, i, 0) + ceil((double)ch.column_width_90 / 2);

			if (kick > 0)
			{
				int length = snprintf(NULL, 0, "KICK %d", kick) + 1;
				char* text = malloc(length * sizeof(char));
				snprintf(text, length, "KICK %d", kick);
				render_text(text, cx, y);
				free(text);
			}
			else
			{
				render_text("BASIC", cx, y);
			}
		}

		// State Labels
		if (ch.show_labels)
		{
			int cx = playfield_x(ROTATION_CW, -1, 0) + ceil((double)ch.column_width_90 / 2);

			for (int i = 0; i < rs.nstates; i++)
			{
				if (rs.states[i].hide_90) continue;
				y = playfield_y(i + 1, ROTATION_CW) - FIELD_LABEL_SPACE - FONT_HEIGHT;
				char* text = malloc(2 * sizeof(char));
				snprintf(text, 2, "%c", rs.states[i].label);
				render_text(text, cx, y);
				free(text);
			}
		}
	}

	if (include_180())
	{
		int x = ch.start_x_180 + ceil((double)ch.width_180 / 2);
		int y = ch.start_y_180 + HEADER_PADDING + FRAME_THICKNESS;

		// Primary Heading (Rotation Type)
		render_text("180 ROTATION", x, y);

		// Secondary Headings (Kick Numbers)
		y += ch.header_spacing;

		for (int i = 0; i < ch.max_180; i++)
		{
			int kick = i + (rs.show_basic ? 0 : 1);
			int cx = playfield_x(ROTATION_180, i, 0) + ceil((double)ch.column_width_180 / 2);

			if (kick > 0)
			{
				int length = snprintf(NULL, 0, "KICK %d", kick) + 1;
				char* text = malloc(length * sizeof(char));
				snprintf(text, length, "KICK %d", kick);
				render_text(text, cx, y);
				free(text);
			}
			else
			{
				render_text("BASIC", cx, y);
			}
		}

		// State Labels
		if (ch.show_labels)
		{
			int cx = playfield_x(ROTATION_180, -1, 0) + ceil((double)ch.column_width_180 / 2);

			for (int i = 0; i < rs.nstates; i++)
			{
				if (rs.states[i].hide_180) continue;
				y = playfield_y(i + 1, ROTATION_180) - FIELD_LABEL_SPACE - FONT_HEIGHT;
				char* text = malloc(2 * sizeof(char));
				snprintf(text, 2, "%c", rs.states[i].label);
				render_text(text, cx, y);
				free(text);
			}
		}
	}
}

void render_icons()
{
	rotation_state state = rs.states[0];
	offset init = state.blocks.offsets[0];
	
	int bounds[4] = { init.x, init.x, init.y, init.y };

	for (int i = 0; i < state.blocks.length; i++)
	{
		offset o = state.blocks.offsets[i];

		if (o.x < bounds[BOUND_MIN_X])
		{
			bounds[BOUND_MIN_X] = o.x;
		}

		if (o.x > bounds[BOUND_MAX_X])
		{
			bounds[BOUND_MAX_X] = o.x;
		}

		if (o.y < bounds[BOUND_MIN_Y])
		{
			bounds[BOUND_MIN_Y] = o.x;
		}

		if (o.y > bounds[BOUND_MAX_Y])
		{
			bounds[BOUND_MAX_Y] = o.y;
		}
	}

	// Midpoints
	double xm = (double)(bounds[BOUND_MIN_X] + bounds[BOUND_MAX_X]) / 2;
	double ym = (double)(bounds[BOUND_MIN_Y] + bounds[BOUND_MAX_Y]) / 2;

	// Block Offsets - when calculating the pixel offsets below, these ensure the polyomino is
	// centred in the header
	double xb90 = rs.bounds_90[BOUND_MAX_X] + rs.bounds_90[BOUND_MIN_X];
	double xb180 = rs.bounds_180[BOUND_MAX_X] + rs.bounds_180[BOUND_MIN_X];
	
	// Pixel Offsets relative to the top-centre of the header
	double xo90 = (-xm + xb90 / 2) * (double)(BLOCK_SIZE + BLOCK_SPACE);
	double xo180 = (-xm + xb180 / 2) * (double)(BLOCK_SIZE + BLOCK_SPACE);
	double yo = (ym - 0.5) * (double)(BLOCK_SIZE + BLOCK_SPACE);

	int x = 0;
	int y = 0;
	SDL_Color sc = get_colour(rs.colour_block);

	if (include_90())
	{
		x = playfield_centre_x(ROTATION_CW, -1) + ceil(xo90);
		y = ch.start_y_90 + ch.header_spacing + FRAME_THICKNESS + floor(yo);
		render_blocks(state.blocks, ZERO_KICK, sc, x, y);
	}

	if (include_180())
	{
		x = playfield_centre_x(ROTATION_180, -1) + ceil(xo180);
		y = ch.start_y_180 + ch.header_spacing + FRAME_THICKNESS + floor(yo);
		render_blocks(state.blocks, ZERO_KICK, sc, x, y);
	}
}

void render_playfields()
{
	SDL_Color sc = get_colour(rs.colour_ghost);

	for (int i = 0; i < rs.nstates; i++)
	{
		rotation_state state = rs.states[i];

		// CW Rotation + 90-degree States
		if (include_cw())
		{
			for (int cw = -1; cw < state.rotate_cw.length; cw++)
			{
				if (state.hide_90) continue;
				int x = playfield_x(ROTATION_CW, cw, 1);
				int y = playfield_y(i, ROTATION_CW);
				int cx = playfield_centre_x(ROTATION_CW, cw);
				int cy = playfield_centre_y(i, ROTATION_CW);

				rotation_state dest = rs.state_dependent && cw >= 0
					? rs.states[next_state_cw(i)]
					: state;

				exlist extras = cw < rs.extend_extra ? dest.extras : (exlist) { NULL, 0 };
				offset kick = cw >= 0 ? state.rotate_cw.offsets[cw] : ZERO_KICK;

				if (!playfield_hidden(i, ROTATION_CW, cw))
				{
					render_playfield(x, y, ROTATION_CW);
					render_blocks(state.blocks, ZERO_KICK, sc, cx, cy);
					render_piece(dest.blocks, extras, kick, cx, cy);
				}
			}
		}

		// CCW Rotation
		if (include_ccw())
		{
			for (int ccw = 0; ccw < state.rotate_ccw.length; ccw++)
			{
				if (state.hide_90) continue;
				int x = playfield_x(ROTATION_CCW, ccw, 1);
				int y = playfield_y(i, ROTATION_CCW);
				int cx = playfield_centre_x(ROTATION_CCW, ccw);
				int cy = playfield_centre_y(i, ROTATION_CCW);

				rotation_state dest = rs.state_dependent && ccw >= 0
					? rs.states[next_state_ccw(i)]
					: state;

				exlist extras = ccw < rs.extend_extra ? dest.extras : (exlist) { NULL, 0 };
				offset kick = state.rotate_ccw.offsets[ccw];

				if (!playfield_hidden(i, ROTATION_CCW, ccw))
				{
					render_playfield(x, y, ROTATION_CCW);
					render_blocks(state.blocks, ZERO_KICK, sc, cx, cy);
					render_piece(dest.blocks, extras, kick, cx, cy);
				}
			}
		}

		// 180 Rotation + States
		if (include_180())
		{
			for (int f = -1; f < state.rotate_180.length; f++)
			{
				if (state.hide_180) continue;
				int x = playfield_x(ROTATION_180, f, 1);
				int y = playfield_y(i, ROTATION_180);
				int cx = playfield_centre_x(ROTATION_180, f);
				int cy = playfield_centre_y(i, ROTATION_180);

				rotation_state dest = rs.state_dependent && f >= 0
					? rs.states[next_state_180(i)]
					: state;

				exlist extras = f < rs.extend_extra ? dest.extras : (exlist) { NULL, 0 };
				offset kick = f >= 0 ? state.rotate_180.offsets[f] : ZERO_KICK;

				if (!playfield_hidden(i, ROTATION_180, f))
				{
					render_playfield(x, y, ROTATION_180);
					render_blocks(state.blocks, ZERO_KICK, sc, cx, cy);
					render_piece(dest.blocks, extras, kick, cx, cy);
				}
			}
		}
	}
}

void render_covers()
{
	SDL_Color sc = get_colour(rs.colour_cover);
	SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, 64);

	for (int i = 0; i < rs.ncovered; i++)
	{
		playfield_idx cpf = rs.covered[i];
		int x = playfield_x(cpf.rotation, cpf.offset, 1);
		int y = playfield_y(cpf.state, cpf.rotation);

		int w = cpf.rotation == ROTATION_180
			? ch.playfield_width_180
			: ch.playfield_width_90;

		int h = cpf.rotation == ROTATION_180
			? ch.playfield_height_180 - 1
			: ch.playfield_height_90 - 1;

		SDL_FRect cover = { x, y, w, h };
		SDL_RenderFillRect(ch.renderer, &cover);
	}
}

void render_text(char* text, int x, int y)
{
	// All chart text is centre-aligned, with the y position being the top.
	// If text cannot be perfectly central, favour placing it one pixel to the right.
	SDL_Color sc = get_colour(rs.colour_text);
	SDL_Surface* s = TTF_RenderText_Solid(ch.font, text, 0, sc);
	SDL_Texture* t = SDL_CreateTextureFromSurface(ch.renderer, s);
	SDL_FRect r = { x - floor((double)s->w / 2), y, s->w, s->h };
	SDL_RenderTexture(ch.renderer, t, NULL, &r);
	SDL_DestroySurface(s);
	SDL_DestroyTexture(t);
}

void render_playfield(int x, int y, int rotation)
{
	int initial_pr = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MAX_Y]
		: rs.bounds_90[BOUND_MAX_Y];

	int final_pr = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MIN_Y]
		: rs.bounds_90[BOUND_MIN_Y];

	int initial_pc = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MIN_X]
		: rs.bounds_90[BOUND_MIN_X];

	int final_pc = rotation == ROTATION_180
		? rs.bounds_180[BOUND_MAX_X]
		: rs.bounds_90[BOUND_MAX_X];

	SDL_Color sc = get_colour(rs.colour_field);
	SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, sc.a);

	// Playfield Rows
	for (int pr = initial_pr; pr >= final_pr; pr--)
	{
		// Playfield Columns
		for (int pc = initial_pc; pc <= final_pc; pc++)
		{
			SDL_FRect space = { x, y, BLOCK_SIZE, BLOCK_SIZE };
			SDL_RenderFillRect(ch.renderer, &space);
			x += BLOCK_SIZE + BLOCK_SPACE;
		}

		int cols = rotation == ROTATION_180 ? ch.playfield_cols_180 : ch.playfield_cols_90;
		x -= cols * (BLOCK_SIZE + BLOCK_SPACE);
		y += BLOCK_SIZE + BLOCK_SPACE;
	}
}

void render_blocks(offlist blocks, offset kick, SDL_Color col, int x, int y)
{
	SDL_SetRenderDrawColor(ch.renderer, col.r, col.g, col.b, col.a);

	for (int i = 0; i < blocks.length; i++)
	{
		offset block = blocks.offsets[i];

		SDL_FRect block_rect =
		{
			x + (block.x + kick.x) * (BLOCK_SIZE + BLOCK_SPACE),
			y - (block.y + kick.y) * (BLOCK_SIZE + BLOCK_SPACE),
			BLOCK_SIZE,
			BLOCK_SIZE
		};

		SDL_RenderFillRect(ch.renderer, &block_rect);
	}
}

void render_piece(offlist blocks, exlist extras, offset kick, int x, int y)
{
	SDL_Color sc = get_colour(rs.colour_block);
	render_blocks(blocks, kick, sc, x, y);

	// Extras
	for (int i = 0; i < extras.length; i++)
	{
		extra ex = extras.offsets[i];
		sc = get_colour(rs.colours_extra[ex.colour_idx]);
		SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, sc.a);

		SDL_FRect block_rect =
		{
			x + (ex.x + kick.x) * (BLOCK_SIZE + BLOCK_SPACE),
			y - (ex.y + kick.y) * (BLOCK_SIZE + BLOCK_SPACE),
			BLOCK_SIZE,
			BLOCK_SIZE
		};

		SDL_RenderFillRect(ch.renderer, &block_rect);
	}

	// Rotation Centre (always assumed to be at 0,0 + offset)
	if (rs.show_centre)
	{
		sc = get_colour(rs.colour_centre);
		SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, sc.a);

		SDL_FRect centre =
		{
			(x - 1) + kick.x * (BLOCK_SIZE + BLOCK_SPACE),
			(y - 1) - kick.y * (BLOCK_SIZE + BLOCK_SPACE),
			BLOCK_SIZE + 2,
			BLOCK_SIZE + 2
		};

		SDL_RenderRect(ch.renderer, &centre);
	}
}
