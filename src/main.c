// Simple DirectMedia Layer

// headers
#include <SDL/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// screen attributes
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
const int SCREEN_BPP = 32;

// event handler
int handleEvent(SDL_Event *event) {
	while (SDL_PollEvent(event)) {
		if (event->type == SDL_KEYDOWN) {
			SDLKey key = event->key.keysym.sym;
			printf("%d\n", key);
			fflush(stdout);

			if (key == SDLK_ESCAPE) {
				return 1;
			}
		}
	}

	return 0;
}

int main(int argc, char *argv[]) {

	// setup
	SDL_Event event;
	bool quit = false;

	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		printf("Couldn't initialize SDL: %s\n", SDL_GetError());
		exit(1);
	}

	atexit(SDL_Quit);

	SDL_Surface* screen = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_HWSURFACE);

	if (screen == NULL) {
		printf("Couldn't set %dx%dx%d video mode: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_GetError());
		exit(1);
	}

	uint32_t black = SDL_MapRGB(screen->format, 0, 0, 0);
	uint32_t white = SDL_MapRGB(screen ->format, 255, 255, 255);

	// main loop
	while (!quit && SDL_GetTicks() < 10000) {

		if (handleEvent(&event) != 0) {
			quit = true;
		}

		// draw to screen
		SDL_FillRect(screen, NULL, black);

		SDL_Rect rect;
		rect.x = 0;
		rect.y = 0;
		rect.w = 40;
		rect.h = 40;
		SDL_FillRect(screen, &rect, white);

		SDL_Flip(screen);

		SDL_Delay(16);
	}

	return 0;
}
