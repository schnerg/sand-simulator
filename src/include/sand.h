#ifndef SAND_H 
#define SAND_H 

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "app_info.h"
#include "colors.h"

extern enum :u8
{
	EMPTY,
	SAND,
	WATER,
	WEIGHT,
	WALL
}ElementType;



#define SAND_LIMIT 100000

typedef struct
{
	bool on;
	bool settled;
	SDL_Point pos;
	u32 color;
}Grain;

typedef struct
{
	Grain sand[SAND_LIMIT];
	i32 index;
}SandBox;


u0 init_particle( u64 * particles, u8 type, u8 life_time, u32 color, i32 x, i32 y );
u0 update_pixels( u32 *pixels, u64 * particles );
u0 update_particles( u64 * particles );

u0 init_grain( Grain * grain, bool on, i32 x, i32 y, u32 color );
u0 update_grain( Grain * grain, u32 * pixels );
u0 render_grain( Grain * grain, u32 * pixels );


#endif
