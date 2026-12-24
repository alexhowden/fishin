// Simple DirectMedia Layer

// headers
#include "input.h"
#include "screen.h"
#include <SDL/SDL.h>

int main(void) {

	// setup
	Input input = {0};
	screen_init();

	// main loop
	while (!input.quit) {

		handle_event(&input);

		screen_draw(&input);

		// 1000 / 16 = 62.5 FPS
		SDL_Delay(16);
	}

	// cleanup
	screen_quit();
	return 0;
}
