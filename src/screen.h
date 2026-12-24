#ifndef SCREEN_H
#define SCREEN_H
#include "input.h"
#include <SDL/SDL.h>

// surface attributes
#define CANVAS_WIDTH 320
#define CANVAS_HEIGHT 240
#define CANVAS_BPP 32

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define SCREEN_BPP 32

void screen_init(void);
void screen_draw(Input *input);
void screen_quit(void);

#endif
