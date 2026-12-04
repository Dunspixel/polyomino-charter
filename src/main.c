// polyomino-charter v0.0
// © 2026 Dunspixel

#include <stdlib.h>
#include <stdio.h>
#include <json-c/json.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "../include/chart.h"
#include "../include/font.h"
#include "../include/helper.h"
#include "../include/system.h"

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		printf("Usage: polyomino-charter [input] [output]\n");
		printf("Please specify a JSON file and an output path\n");
		return EXIT_FAILURE;
	}
	else if (argc < 3)
	{
		printf("Usage: polyomino-charter [input] [output]\n");
		printf("Please specify an output path\n");
		return EXIT_FAILURE;
	}

	json_root = json_object_from_file(argv[1]);
	FILE* file = fopen(argv[2], "r");

	if (!json_root)
	{
		printf("The JSON file could not be found\n");
		return EXIT_FAILURE;
	}

	if (file)
	{
		fclose(file);
		printf("A file already exists at the output path - please move or delete it\n");
		return EXIT_FAILURE;
	}

	printf("Parsing Rotation System...\n");
	parse_system();
	json_object_put(json_root);

	if (rs.errors)
	{
		printf("Parse failed with %d errors\n", rs.errors);
		free_system();
		return EXIT_FAILURE;
	}

	SDL_Init(SDL_INIT_VIDEO);

	printf("Calculating Dimensions...\n");
	init_dimensions();

	ch.window = SDL_CreateWindow(NULL, ch.width, ch.height, 0);
	ch.renderer = SDL_CreateRenderer(ch.window, NULL);
	SDL_SetRenderDrawBlendMode(ch.renderer, SDL_BLENDMODE_BLEND);

	SDL_Color sc = get_colour(rs.colour_bg);
	SDL_SetRenderDrawColor(ch.renderer, sc.r, sc.g, sc.b, sc.a);
	SDL_RenderClear(ch.renderer);

	printf("Rendering Frames...\n");
	render_frames();
	render_icons();

	printf("Rendering Text...\n");
	SDL_IOStream* fs = SDL_IOFromConstMem(font, FONT_LEN);
	TTF_Init();
	ch.font = TTF_OpenFontIO(fs, 1, FONT_HEIGHT);
	render_all_text();
	TTF_CloseFont(ch.font);
	TTF_Quit();

	printf("Rendering Playfields...\n");
	render_playfields();

	if (rs.ncovered > 0)
	{
		render_covers();
	}

	printf("Saving Chart...\n");
	SDL_Surface* surface = SDL_RenderReadPixels(ch.renderer, NULL);
	IMG_SavePNG(surface, argv[2]);

	printf("Done!\n");
	SDL_DestroySurface(surface);
	SDL_DestroyRenderer(ch.renderer);
	SDL_DestroyWindow(ch.window);
	SDL_Quit();
	free_system();

	return EXIT_SUCCESS;
}
