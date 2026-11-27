#ifndef GAME_H
#define GAME_H 

#include <SDL3/SDL.h>
#include "sys/global.h"
#include "state.h"
#include "colors.h"


u0 init( State * state );
u0 events( State * state );
u0 update( State * state );
u0 render( State * state );
u0 quit( State * state );

#endif
