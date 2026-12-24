// headers
#include "screen.h"
#include "input.h"
#include "scale.h"
#include <SDL/SDL.h>
#include <stdlib.h>
#include <stdio.h>

static SDL_Surface *video;
static SDL_Surface *canvas;
static SDL_Surface *screen;

static const SDL_Rect boxes[BTN_COUNT] = {
	[BTN_UP] = {70, 120, 20, 20},
	[BTN_DOWN] = {70, 170, 20, 20},
	[BTN_LEFT] = {45, 145, 20, 20},
	[BTN_RIGHT] = {95, 145, 20, 20},

	[BTN_X] = {230, 120, 20, 20},
	[BTN_B] = {230, 170, 20, 20},
	[BTN_Y] = {205, 145, 20, 20},
	[BTN_A] = {255, 145, 20, 20},

	[BTN_SELECT] = {135, 200, 20, 20},
	[BTN_START] = {165, 200, 20, 20},

	[BTN_L1] = {48, 30, 20, 20},
	[BTN_L2] = {116, 30, 20, 20},
	[BTN_R2] = {184, 30, 20, 20},
	[BTN_R1] = {252, 30, 20, 20},

	[BTN_MENU] = {150, 10, 20, 20},
};

void screen_init(void) {
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		printf("Couldn't initialize SDL: %s\n", SDL_GetError());
		exit(1);
	}

	atexit(SDL_Quit);

	video = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_HWSURFACE);

	if (video == NULL) {
		printf("Couldn't set %dx%dx%d video mode: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_GetError());
		exit(1);
	}

	canvas = SDL_CreateRGBSurface(SDL_HWSURFACE, CANVAS_WIDTH, CANVAS_HEIGHT, CANVAS_BPP, 0, 0, 0, 0);

	if (canvas == NULL) {
		printf("Couldn't create %dx%dx%d surface: %s\n", CANVAS_WIDTH, CANVAS_HEIGHT, CANVAS_BPP, SDL_GetError());
		exit(1);
	}

	screen = SDL_CreateRGBSurface(SDL_HWSURFACE, SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, 0, 0, 0, 0);

	if (screen == NULL) {
		printf("Couldn't create %dx%dx%d surface: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_GetError());
		exit(1);
	}
}

void screen_draw(Input *input) {
	// colors
	uint32_t black = SDL_MapRGB(canvas->format, 0, 0, 0);
	uint32_t l_green = SDL_MapRGB(canvas->format, 42, 252, 42);
	uint32_t d_green = SDL_MapRGB(canvas->format, 33, 163, 33);

	// background
	SDL_FillRect(canvas, NULL, black);

	// buttons
	for (int i = 0; i < BTN_COUNT; ++i) {
		SDL_Rect r = boxes[i];
		if (input->held[i]) {
			SDL_FillRect(canvas, &r, d_green);
		} else {
			SDL_FillRect(canvas, &r, l_green);
		}
	}

	// scale up
	SDL_LockSurface(canvas);
	SDL_LockSurface(screen);
	scale_2x(canvas->pixels, canvas->w, canvas->h, canvas->pitch, screen->pixels, screen->pitch);
	SDL_UnlockSurface(canvas);
	SDL_UnlockSurface(screen);

	// draw
	SDL_BlitSurface(screen, NULL, video, NULL);
	SDL_Flip(video);
}

void screen_quit(void) {
	SDL_FreeSurface(canvas);
	SDL_FreeSurface(screen);
}
