#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <json-c/json_object.h>
#include "../include/system.h"
#include "../include/helper.h"

const unsigned int DEFAULT_BG = 0xAE96E4;
const unsigned int DEFAULT_FRAME = 0x000000;
const unsigned int DEFAULT_TEXT = 0x000000;
const unsigned int DEFAULT_FIELD = 0xFFFFFF;
const unsigned int DEFAULT_BLOCK = 0x808080;
const unsigned int DEFAULT_GHOST = 0x404040;
const unsigned int DEFAULT_CENTRE = 0x000000;
const unsigned int DEFAULT_COVER = 0x000000;
const unsigned int DEFAULT_EXTRA = 0x000000;

json_object* json_root;
rotation_system rs =
{
	.show_centre = true,
	.show_basic = true,
	.state_dependent = true,
	.extend_extra = 0,
	.colour_bg = DEFAULT_BG,
	.colour_frame = DEFAULT_FRAME,
	.colour_text = DEFAULT_TEXT,
	.colour_field = DEFAULT_FIELD,
	.colour_block = DEFAULT_BLOCK,
	.colour_ghost = DEFAULT_GHOST,
	.colour_centre = DEFAULT_CENTRE,
	.colour_cover = DEFAULT_COVER,
	.colours_extra = NULL,
	.ncolours_extra = 0,
	.bounds_90 = { 0, 0, 0, 0 },
	.bounds_180 = { 0, 0, 0, 0 },
	.states = NULL,
	.nstates = 0,
	.states_show_90 = 0,
	.states_show_180 = 0,
	.covered = NULL,
	.ncovered = 0,
	.hidden = NULL,
	.nhidden = 0,
	.errors = 0,
};

void parse_system()
{
	json_object* jshow_centre;
	json_object* jshow_basic;
	json_object* jstate_dependent;
	json_object* jextend_extra;
	json_object* jcolour_bg;
	json_object* jcolour_frame;
	json_object* jcolour_text;
	json_object* jcolour_field;
	json_object* jcolour_block;
	json_object* jcolour_ghost;
	json_object* jcolour_centre;
	json_object* jcolour_cover;
	json_object* jcolours_extra;
	json_object* jbounds_90;
	json_object* jbounds_180;
	json_object* jstates;
	json_object* jcovered;
	json_object* jhidden;

	json_object_object_get_ex(json_root, "show_centre", &jshow_centre);
	json_object_object_get_ex(json_root, "show_basic", &jshow_basic);
	json_object_object_get_ex(json_root, "state_dependent", &jstate_dependent);
	json_object_object_get_ex(json_root, "extend_extra", &jextend_extra);
	json_object_object_get_ex(json_root, "colour_bg", &jcolour_bg);
	json_object_object_get_ex(json_root, "colour_frame", &jcolour_frame);
	json_object_object_get_ex(json_root, "colour_text", &jcolour_text);
	json_object_object_get_ex(json_root, "colour_field", &jcolour_field);
	json_object_object_get_ex(json_root, "colour_block", &jcolour_block);
	json_object_object_get_ex(json_root, "colour_ghost", &jcolour_ghost);
	json_object_object_get_ex(json_root, "colour_centre", &jcolour_centre);
	json_object_object_get_ex(json_root, "colour_cover", &jcolour_cover);
	json_object_object_get_ex(json_root, "colours_extra", &jcolours_extra);
	json_object_object_get_ex(json_root, "bounds_90", &jbounds_90);
	json_object_object_get_ex(json_root, "bounds_180", &jbounds_180);
	json_object_object_get_ex(json_root, "states", &jstates);
	json_object_object_get_ex(json_root, "covered", &jcovered);
	json_object_object_get_ex(json_root, "hidden", &jhidden);

	if (jshow_centre)
	{
		rs.show_centre = json_object_get_boolean(jshow_centre);
	}

	if (jshow_basic)
	{
		rs.show_basic = json_object_get_boolean(jshow_basic);
	}

	if (jstate_dependent)
	{
		rs.state_dependent = json_object_get_boolean(jstate_dependent);
	}

	if (jextend_extra)
	{
		rs.extend_extra = json_object_get_int(jextend_extra);
	}

	if (jcolour_bg)
	{
		rs.colour_bg = parse_hex(jcolour_bg, "bg", DEFAULT_BG);
	}

	if (jcolour_frame)
	{
		rs.colour_frame = parse_hex(jcolour_frame, "frame", DEFAULT_FRAME);
	}

	if (jcolour_text)
	{
		rs.colour_text = parse_hex(jcolour_text, "text", DEFAULT_TEXT);
	}

	if (jcolour_field)
	{
		rs.colour_field = parse_hex(jcolour_field, "field", DEFAULT_FIELD);
	}

	if (jcolour_block)
	{
		rs.colour_block = parse_hex(jcolour_block, "block", DEFAULT_BLOCK);
	}

	if (jcolour_ghost)
	{
		rs.colour_ghost = parse_hex(jcolour_ghost, "ghost", DEFAULT_GHOST);
	}

	if (jcolour_centre)
	{
		rs.colour_centre = parse_hex(jcolour_centre, "centre", DEFAULT_CENTRE);
	}

	if (jcolour_cover)
	{
		rs.colour_cover = parse_hex(jcolour_cover, "cover", DEFAULT_COVER);
	}

	if (jcolours_extra)
	{
		rs.ncolours_extra = json_object_array_length(jcolours_extra);
		rs.colours_extra = malloc(rs.ncolours_extra * sizeof(unsigned int));

		for (int i = 0; i < rs.ncolours_extra; i++)
		{
			json_object* jextra = json_object_array_get_idx(jcolours_extra, i);
			rs.colours_extra[i] = parse_hex(jextra, "extra", DEFAULT_EXTRA);

		}
	}

	if (jbounds_90)
	{
		if (json_object_array_length(jbounds_90) != BOUND_ARRAY_LEN)
		{
			printf("bounds_90 must have %d elements\n", BOUND_ARRAY_LEN);
			rs.errors++;
		}

		for (int i = 0; i < BOUND_ARRAY_LEN; i++)
		{
			json_object* jbound = json_object_array_get_idx(jbounds_90, i);
			rs.bounds_90[i] = json_object_get_int(jbound);
		}
	}

	if (jbounds_180)
	{
		if (json_object_array_length(jbounds_180) != BOUND_ARRAY_LEN)
		{
			printf("bounds_180 must have %d elements\n", BOUND_ARRAY_LEN);
			rs.errors++;
		}

		for (int i = 0; i < BOUND_ARRAY_LEN; i++)
		{
			json_object* jbound = json_object_array_get_idx(jbounds_180, i);
			rs.bounds_180[i] = json_object_get_int(jbound);
		}
	}

	if (jstates)
	{
		rs.nstates = json_object_array_length(jstates);
		rs.states = malloc(rs.nstates * sizeof(rotation_state));

		if (rs.nstates == 0)
		{
			printf("states must have at least one element\n");
			rs.errors++;
		}

		for (int i = 0; i < rs.nstates; i++)
		{
			rotation_state state =
			{
				.label = '\0',
				.blocks = { .offsets = NULL, .length = 0 },
				.extras = { .offsets = NULL, .length = 0 },
				.rotate_cw = { .offsets = NULL, .length = 0 },
				.rotate_ccw = { .offsets = NULL, .length = 0 },
				.rotate_180 = { .offsets = NULL, .length = 0 },
				.hide_90 = false,
				.hide_180 = false
			};

			json_object* jstate = json_object_array_get_idx(jstates, i);
			json_object* jlabel;
			json_object* jblocks;
			json_object* jextras;
			json_object* jrotate_cw;
			json_object* jrotate_ccw;
			json_object* jrotate_180;
			json_object* jhide_90;
			json_object* jhide_180;

			json_object_object_get_ex(jstate, "label", &jlabel);
			json_object_object_get_ex(jstate, "blocks", &jblocks);
			json_object_object_get_ex(jstate, "extras", &jextras);
			json_object_object_get_ex(jstate, "rotate_cw", &jrotate_cw);
			json_object_object_get_ex(jstate, "rotate_ccw", &jrotate_ccw);
			json_object_object_get_ex(jstate, "rotate_180", &jrotate_180);
			json_object_object_get_ex(jstate, "hide_90", &jhide_90);
			json_object_object_get_ex(jstate, "hide_180", &jhide_180);

			if (jlabel)
			{
				state.label = json_object_get_string(jlabel)[0];
			}

			if (jblocks)
			{
				offlist ol;
				ol.length = json_object_array_length(jblocks);
				ol.offsets = malloc(ol.length * sizeof(offset));

				for (int j = 0; j < ol.length; j++)
				{
					json_object* jblock = json_object_array_get_idx(jblocks, j);

					if (json_object_array_length(jblock) == OFFSET_ARRAY_LEN)
					{
						json_object* jx = json_object_array_get_idx(jblock, 0);
						json_object* jy = json_object_array_get_idx(jblock, 1);
						ol.offsets[j].x = json_object_get_int(jx);
						ol.offsets[j].y = json_object_get_int(jy);
					}
					else
					{
						printf("states[%d].blocks[%d] ", i, j);
						printf("must have %d elements\n", OFFSET_ARRAY_LEN);
						rs.errors++;
					}
				}

				state.blocks = ol;
			}
			else
			{
				printf("states[%d] - blocks is required\n", i);
				rs.errors++;
			}

			if (jextras)
			{
				exlist el;
				el.length = json_object_array_length(jextras);
				el.offsets = malloc(el.length * sizeof(extra));

				for (int j = 0; j < el.length; j++)
				{
					json_object* jextra = json_object_array_get_idx(jextras, j);

					if (json_object_array_length(jextra) == EXTRA_ARRAY_LEN)
					{
						json_object* jx = json_object_array_get_idx(jextra, 0);
						json_object* jy = json_object_array_get_idx(jextra, 1);
						json_object* jc = json_object_array_get_idx(jextra, 2);
						int colour_idx = json_object_get_int(jc);
						el.offsets[j].x = json_object_get_int(jx);
						el.offsets[j].y = json_object_get_int(jy);
						el.offsets[j].colour_idx = colour_idx;

						if (colour_idx >= rs.ncolours_extra)
						{
							printf("states[%d].extras[%d] - ", i, j);
							rs.errors++;

							if (jcolours_extra)
							{
								printf("colours_extra does not include index %d\n", colour_idx);
							}
							else
							{
								printf("colours_extra is required for extra blocks\n");
							}
						}
					}
					else
					{
						printf("states[%d].extras[%d] ", i, j);
						printf("must have %d elements\n", EXTRA_ARRAY_LEN);
						rs.errors++;
					}
				}

				state.extras = el;
			}

			if (jrotate_cw)
			{
				if (!jbounds_90)
				{
					printf("states[%d] - bounds_90 is required with rotate_cw\n", i);
					rs.errors++;
				}

				offlist ol;
				ol.length = json_object_array_length(jrotate_cw);
				ol.offsets = malloc(ol.length * sizeof(offset));

				for (int j = 0; j < ol.length; j++)
				{
					json_object* jr = json_object_array_get_idx(jrotate_cw, j);

					if (json_object_array_length(jr) == OFFSET_ARRAY_LEN)
					{
						json_object* jx = json_object_array_get_idx(jr, 0);
						json_object* jy = json_object_array_get_idx(jr, 1);
						ol.offsets[j].x = json_object_get_int(jx);
						ol.offsets[j].y = json_object_get_int(jy);
					}
					else
					{
						printf("states[%d].rotate_cw[%d] ", i, j);
						printf("must have %d elements\n", OFFSET_ARRAY_LEN);
						rs.errors++;
					}
				}

				state.rotate_cw = ol;
			}

			if (jrotate_ccw)
			{
				if (!jbounds_90)
				{
					printf("states[%d] - bounds_90 is required with rotate_ccw\n", i);
					rs.errors++;
				}

				offlist ol;
				ol.length = json_object_array_length(jrotate_ccw);
				ol.offsets = malloc(ol.length * sizeof(offset));

				for (int j = 0; j < ol.length; j++)
				{
					json_object* jr = json_object_array_get_idx(jrotate_ccw, j);

					if (json_object_array_length(jr) == OFFSET_ARRAY_LEN)
					{
						json_object* jx = json_object_array_get_idx(jr, 0);
						json_object* jy = json_object_array_get_idx(jr, 1);
						ol.offsets[j].x = json_object_get_int(jx);
						ol.offsets[j].y = json_object_get_int(jy);
					}
					else
					{
						printf("states[%d].rotate_ccw[%d] ", i, j);
						printf("must have %d elements\n", OFFSET_ARRAY_LEN);
						rs.errors++;
					}
				}

				state.rotate_ccw = ol;
			}

			if (jrotate_180)
			{
				if (!jbounds_180)
				{
					printf("states[%d] - bounds_180 is required with rotate_180\n", i);
					rs.errors++;
				}

				offlist ol;
				ol.length = json_object_array_length(jrotate_180);
				ol.offsets = malloc(ol.length * sizeof(offset));

				for (int j = 0; j < ol.length; j++)
				{
					json_object* jr = json_object_array_get_idx(jrotate_180, j);

					if (json_object_array_length(jr) == OFFSET_ARRAY_LEN)
					{
						json_object* jx = json_object_array_get_idx(jr, 0);
						json_object* jy = json_object_array_get_idx(jr, 1);
						ol.offsets[j].x = json_object_get_int(jx);
						ol.offsets[j].y = json_object_get_int(jy);
					}
					else
					{
						printf("states[%d].rotate_180[%d] ", i, j);
						printf("must have %d elements\n", OFFSET_ARRAY_LEN);
						rs.errors++;
					}
				}

				state.rotate_180 = ol;
			}

			if (!jrotate_cw && !jrotate_ccw && !jrotate_180)
			{
				printf("states[%d] must have at least one offset list ", i);
				printf("(rotate_cw, rotate_ccw, or rotate_180)\n");
				rs.errors++;
			}

			if (jhide_90)
			{
				state.hide_90 = json_object_get_boolean(jhide_90);
				rs.states_show_90 += !state.hide_90;
			}
			else
			{
				rs.states_show_90++;
			}

			if (jhide_180)
			{
				state.hide_180 = json_object_get_boolean(jhide_180);
				rs.states_show_180 += !state.hide_180;
			}
			else
			{
				rs.states_show_180++;
			}

			rs.states[i] = state;
		}
	}
	else
	{
		printf("states is required\n");
		rs.errors++;
	}

	if (jcovered)
	{
		rs.ncovered = json_object_array_length(jcovered);
		rs.covered = malloc(rs.ncovered * sizeof(playfield_idx));

		for (int i = 0; i < rs.ncovered; i++)
		{
			json_object* jf = json_object_array_get_idx(jcovered, i);

			if (json_object_array_length(jf) == FIELD_ARRAY_LEN)
			{
				json_object* js = json_object_array_get_idx(jf, 0);
				json_object* jr = json_object_array_get_idx(jf, 1);
				json_object* jo = json_object_array_get_idx(jf, 2);
				rs.covered[i].state = json_object_get_int(js);
				rs.covered[i].rotation = json_object_get_int(jr);
				rs.covered[i].offset = json_object_get_int(jo);
			}
			else
			{
				printf("covered[%d] - must have %d elements\n", i, FIELD_ARRAY_LEN);
				rs.errors++;
			}
		}
	}

	if (jhidden)
	{
		rs.nhidden = json_object_array_length(jhidden);
		rs.hidden = malloc(rs.nhidden * sizeof(playfield_idx));

		for (int i = 0; i < rs.nhidden; i++)
		{
			json_object* jf = json_object_array_get_idx(jhidden, i);

			if (json_object_array_length(jf) == FIELD_ARRAY_LEN)
			{
				json_object* js = json_object_array_get_idx(jf, 0);
				json_object* jr = json_object_array_get_idx(jf, 1);
				json_object* jo = json_object_array_get_idx(jf, 2);
				rs.hidden[i].state = json_object_get_int(js);
				rs.hidden[i].rotation = json_object_get_int(jr);
				rs.hidden[i].offset = json_object_get_int(jo);
			}
			else
			{
				printf("hidden[%d] must have %d elements\n", i, FIELD_ARRAY_LEN);
				rs.errors++;
			}
		}
	}
}

void free_system()
{
	if (rs.colours_extra)
	{
		free(rs.colours_extra);
	}

	if (rs.states)
	{
		for (int i = 0; i < rs.nstates; i++)
		{
			if (rs.states[i].blocks.offsets)
			{
				free(rs.states[i].blocks.offsets);
			}
			
			if (rs.states[i].extras.offsets)
			{
				free(rs.states[i].extras.offsets);
			}

			if (rs.states[i].rotate_cw.offsets)
			{
				free(rs.states[i].rotate_cw.offsets);
			}
			
			if (rs.states[i].rotate_ccw.offsets)
			{
				free(rs.states[i].rotate_ccw.offsets);
			}

			if (rs.states[i].rotate_180.offsets)
			{
				free(rs.states[i].rotate_180.offsets);
			}
		}

		free(rs.states);
	}

	if (rs.covered)
	{
		free(rs.covered);
	}

	if (rs.hidden)
	{
		free(rs.hidden);
	}
}
