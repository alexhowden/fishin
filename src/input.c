// headers
#include "input.h"
#include <SDL/SDL.h>
#include <stdio.h>
#include <stdbool.h>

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

// event handler
void handle_event(Input *input) {
	SDL_Event event;

	while (SDL_PollEvent(&event)) {
		SDLKey key = event.key.keysym.sym;
		Button btn = key_to_button(key);

		switch(event.type) {
			case SDL_KEYDOWN: {

				if (btn != BTN_NONE) {
					input->held[btn] = true;
				}

				if (btn == BTN_MENU) {
					input->quit = true;
				}

				if ((btn == BTN_START && input->held[BTN_SELECT]) || (btn == BTN_SELECT && input->held[BTN_START])) {
					input->quit = true;
				}

				printf("%d pressed\n", key);
				fflush(stdout);

				break;
			}
			case SDL_KEYUP: {
				if (btn != BTN_NONE) {
					input->held[btn] = false;
				}

				printf("%d released\n", key);
				fflush(stdout);

				break;
			}

		}
	}
}
