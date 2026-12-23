// headers
#ifndef INPUT_H
#define INPUT_H
#include <SDL/SDL.h>
#include <stdbool.h>

/*
mmp keysym mappings

up : 273 : SDLK_UP
down : 274 : SDLK_DOWN
left : 276 : SDLK_LEFT
right : 275 : SDLK_RIGHT
a : 32 : SDLK_SPACE
b : 306 : SDLK_LCTRL
x : 304 : SDLK_LSHIFT
y : 308 :SDLK_LALT
L1 : 101 : SDLK_e
R1 : 116 : SDLK_t
L2 : 9 : SDLK_TAB
R2 : 8 : SDLK_BACKSPACE
select : 305 : SDLK_RCTRL
start : 13 : SDLK_RETURN
menu : 27 : SDLK_ESCAPE
*/

typedef enum {
	BTN_NONE = -1,
	BTN_UP,
	BTN_DOWN,
	BTN_LEFT,
	BTN_RIGHT,
	BTN_A,
	BTN_B,
	BTN_X,
	BTN_Y,
	BTN_L1,
	BTN_R1,
	BTN_L2,
	BTN_R2,
	BTN_SELECT,
	BTN_START,
	BTN_MENU,
	BTN_COUNT
} Button;

typedef struct {
	bool held[BTN_COUNT];
	bool quit;
} Input;

static Button key_to_button(SDLKey key);
void game_init(SDL_Surface **video, SDL_Surface **screen);
int handle_event(SDL_Event *event, Input *input);

#endif
