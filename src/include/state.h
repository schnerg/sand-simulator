#ifndef STATE_H 
#define STATE_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "sys/global.h"
#include "app_info.h"
#include "ui.h"
#include "sand.h"


typedef struct
{
	bool done;
	SDL_Window * window;
	SDL_Renderer * renderer;
	SDL_Texture * texture;
	u32 pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
	u64 sandbox[SCREEN_WIDTH * SCREEN_HEIGHT];
	//SandBox sandbox;
	Mouse mouse;
	f64 delta_time;
	f64 accumulator;

}State;

#endif
