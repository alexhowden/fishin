// Simple DirectMedia Layer

// headers
#include "input.h"
#include <SDL/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

static const SDL_Rect boxes[BTN_COUNT] = {
	[BTN_UP] = {140, 240, 40, 40},
	[BTN_DOWN] = {140, 340, 40, 40},
	[BTN_LEFT] = {90, 290, 40, 40},
	[BTN_RIGHT] = {190, 290, 40, 40},

	[BTN_X] = {460, 240, 40, 40},
	[BTN_B] = {460, 340, 40, 40},
	[BTN_Y] = {410, 290, 40, 40},
	[BTN_A] = {510, 290, 40, 40},

	[BTN_SELECT] = {270, 400, 40, 40},
	[BTN_START] = {330, 400, 40, 40},

	[BTN_L1] = {96, 60, 40, 40},
	[BTN_L2] = {232, 60, 40, 40},
	[BTN_R2] = {368, 60, 40, 40},
	[BTN_R1] = {504, 60, 40, 40},

	[BTN_MENU] = {300, 20, 40, 40},
};

int main(void) {

	// setup
	Input input = {0};
	SDL_Event event;

	SDL_Surface *video;
	SDL_Surface *screen;
	game_init(&video, &screen);
	atexit(SDL_Quit);

	uint32_t black = SDL_MapRGB(screen->format, 0, 0, 0);
	// uint32_t white = SDL_MapRGB(screen ->format, 255, 255, 255);
	uint32_t l_green = SDL_MapRGB(screen ->format, 42, 252, 42);
	uint32_t d_green = SDL_MapRGB(screen ->format, 33, 163, 33);

	// main loop
	while (!input.quit) {

		// draw to screen
		SDL_FillRect(screen, NULL, black);

		// SDL_Rect rect = {0, 0, 40, 40};
		// SDL_FillRect(screen, &rect, white);

		for (int i = 0; i < BTN_COUNT; ++i) {
			SDL_Rect r = boxes[i];
			if (input.held[i]) {
				SDL_FillRect(screen, &r, d_green);
			} else {
				SDL_FillRect(screen, &r, l_green);
			}
		}

		// draw to screen
		SDL_BlitSurface(screen, NULL, video, NULL);
		SDL_Flip(video);

		// refresh rate
		SDL_Delay(16);
	}

	// cleanup
	SDL_FreeSurface(screen);
	return 0;
}
