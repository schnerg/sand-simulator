#include "include/game.h"

u0 init( State * state )
{
	SDL_Init( SDL_INIT_VIDEO );
	state->done = false;
	state->window = SDL_CreateWindow( "Sand! :D", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_RESIZABLE );
	state->renderer = SDL_CreateGPURenderer( NULL, state->window );
	SDL_SetRenderLogicalPresentation( state->renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX );
	state->texture = SDL_CreateTexture( state->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT );
	state->accumulator = 0; 
	for( i32 y = 0; y < SCREEN_HEIGHT; y++ )
		for( i32 x = 0; x < SCREEN_WIDTH; x++ )
			init_particle( state->sandbox, EMPTY, 0, BACKGROUND, x, y );
	return;
}


u0 events( State * state )
{
	f32 raw_x, raw_y;
	SDL_MouseButtonFlags mouse_flags = SDL_GetMouseState( &raw_x, &raw_y );
	SDL_RenderCoordinatesFromWindow( state->renderer, raw_x, raw_y, &state->mouse.x, &state->mouse.y );
	if(  SDL_BUTTON_MASK(SDL_BUTTON_LEFT) == mouse_flags )
			init_particle( state->sandbox, WATER, 0, BRIGHT_BLUE, (i32)state->mouse.x, (i32)state->mouse.y);
	if(  SDL_BUTTON_MASK(SDL_BUTTON_RIGHT) == mouse_flags )
			init_particle( state->sandbox, SAND, 0, FADED_YELLOW , (i32)state->mouse.x, (i32)state->mouse.y);
	SDL_Event e;
	while( SDL_PollEvent( &e ) )
	{
		switch( e.type )
		{
			case SDL_EVENT_QUIT:
			{
				state->done = true;
			}break;
			default:
			{
			}break;
		}
	}

	return;
}

u0 update( State * state )
{
	state->accumulator += state->delta_time;
	if( state->accumulator > 16.666666667 )
	{
		update_particles( state->sandbox );
		state->accumulator -= 16.666666667;
	}
	return;
}


u0 render( State * state )
{
	SDL_SetRenderDrawColor( state->renderer, 0, 0, 0, 255 );
	SDL_RenderClear( state->renderer );
	
	for( i32 i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++ )
		state->pixels[i] = BACKGROUND;
	update_pixels( state->pixels, state->sandbox );
	
	SDL_UpdateTexture( state->texture, NULL, state->pixels, SCREEN_WIDTH * 4 );
	SDL_RenderTexture( state->renderer, state->texture, NULL, NULL);
	SDL_RenderPresent( state->renderer );
	return;
}


u0 quit( State * state )
{
	SDL_DestroyWindow( state->window );
	SDL_DestroyRenderer( state->renderer );
	SDL_Quit();	
	return;
}
