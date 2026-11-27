#include "include/main.h"


i32 main( )
{
	State state;
	init( &state );
	u64 current_time;// last_time = SDL_GetTicks();
	while( !state.done )
	{
		current_time = SDL_GetTicks();
		events( &state );
		update( &state );
		render( &state );
		state.delta_time = SDL_GetTicks() - current_time;
	}
	quit( &state );
	return 0;
}
