// headers
#include "input.h"
#include <SDL/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// screen attributes
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
const int SCREEN_BPP = 32;

static Button key_to_button(SDLKey key) {
	switch(key) {
		case SDLK_UP:
			return BTN_UP;
		case SDLK_DOWN:
			return BTN_DOWN;
		case SDLK_LEFT:
			return BTN_LEFT;
		case SDLK_RIGHT:
			return BTN_RIGHT;
		case SDLK_SPACE:
			return BTN_A;
		case SDLK_LCTRL:
			return BTN_B;
		case SDLK_LSHIFT:
			return BTN_X;
		case SDLK_LALT:
			return BTN_Y;
		case SDLK_e:
			return BTN_L1;
		case SDLK_t:
			return BTN_R1;
		case SDLK_TAB:
			return BTN_L2;
		case SDLK_BACKSPACE:
			return BTN_R2;
		case SDLK_RCTRL:
			return BTN_SELECT;
		case SDLK_RETURN:
			return BTN_START;
		case SDLK_ESCAPE:
			return BTN_MENU;
		default:
			return BTN_NONE;
	}
}

void game_init(SDL_Surface **video, SDL_Surface **screen) {
	if (SDL_Init(SDL_INIT_VIDEO) != 0) {
		printf("Couldn't initialize SDL: %s\n", SDL_GetError());
		exit(1);
	}

	*video = SDL_SetVideoMode(SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_HWSURFACE);

	*screen = SDL_CreateRGBSurface(SDL_HWSURFACE, SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, 0, 0, 0, 0);

	if (video == NULL) {
		printf("Couldn't set %dx%dx%d video mode: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_GetError());
		exit(1);
	}
	if (screen == NULL) {
		printf("Couldn't create %dx%dx%d surface: %s\n", SCREEN_WIDTH, SCREEN_HEIGHT, SCREEN_BPP, SDL_GetError());
		exit(1);
	}
}

// event handler
int handle_event(SDL_Event *event, Input *input) {
	while (SDL_PollEvent(event)) {
		SDLKey key = event->key.keysym.sym;
		Button btn = key_to_button(key);

		switch(event->type) {
			case SDL_KEYDOWN: {
				if (btn == BTN_MENU) {
					input->quit = true;
				}

				input->held[btn] = true;

				printf("%d pressed\n", key);
				fflush(stdout);

				break;
			}
			case SDL_KEYUP: {
				input->held[btn] = false;

				printf("%d released\n", key);
				fflush(stdout);

				break;
			}

		}
	}

	return 0;
}
