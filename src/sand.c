#include "include/sand.h"



u64 init_u64( u8 type, u8 life_time, u32 color  )
{
	u64 grain = ( (u64)color <<32 |	(u64)life_time << 24 | (u64)type << 16 );
	//print_binary( grain );
	return grain;
}


u0 init_particle( u64 * particles, u8 type, u8 life_time, u32 color, i32 x, i32 y )
{
	u64 pixel = init_u64( type, life_time, color );
	particles[( y * SCREEN_WIDTH ) + x] = pixel;
	return;
}


u0 update_particles( u64 * particles )
{
	static bool left;
	if( left == true )
		left = false;
	else
		left = true;
	for( i32 y = SCREEN_HEIGHT - 1; y > 0; y-- )
	{
		for( i32 x = 0; x < SCREEN_WIDTH; x++ )
		{
			u8 type = (u8)(particles[y *SCREEN_WIDTH +x]>>16 );
	
			if( type == EMPTY )
				continue; 
			else if( type == WATER )
			{
				if( y < SCREEN_HEIGHT - 1 )
				{
					if( (u8)(particles[(y + 1) * SCREEN_WIDTH + x] >> 16 ) == EMPTY )
					{
						particles[(y + 1) * SCREEN_WIDTH + x] = particles[y * SCREEN_WIDTH + x];
						init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
					}
					
					if( left == true )
					{
						if( x > 0 && (u8)(particles[(y ) * SCREEN_WIDTH + (x -1)] >> 16 ) == EMPTY )
						{
							particles[(y) * SCREEN_WIDTH + (x -1 )] = particles[y * SCREEN_WIDTH + x];
							init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
						}
					
						else if( x < SCREEN_WIDTH -1 && (u8)(particles[(y ) * SCREEN_WIDTH + (x +1)] >> 16 ) == EMPTY )
						{
							particles[(y) * SCREEN_WIDTH + (x + 1 )] = particles[y * SCREEN_WIDTH + x];
							init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
						}
					}
					else
					{
						if( x < SCREEN_WIDTH - 1 && (u8)(particles[(y ) * SCREEN_WIDTH + (x +1)] >> 16 ) == EMPTY )
						{
							particles[(y) * SCREEN_WIDTH + (x + 1 )] = particles[y * SCREEN_WIDTH + x];
							init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
						}
						else if( x > 0 && (u8)(particles[(y ) * SCREEN_WIDTH + (x -1)] >> 16 ) == EMPTY )
						{
							particles[(y) * SCREEN_WIDTH + (x -1 )] = particles[y * SCREEN_WIDTH + x];
							init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
						}
					}
				}
			}
			else if( type == SAND )
			{
				if( y < SCREEN_HEIGHT - 1 )
				{
					if( (u8)(particles[(y + 1) * SCREEN_WIDTH + x] >> 16 ) == EMPTY )
					{
						particles[(y + 1) * SCREEN_WIDTH + x] = particles[y * SCREEN_WIDTH + x];
						init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
					}
					else if( (u8)(particles[(y + 1) * SCREEN_WIDTH + x] >> 16 ) == WATER )
					{
						u64 temp = particles[(y + 1) * SCREEN_WIDTH + x] ;
						particles[(y + 1) * SCREEN_WIDTH + x] = particles[y * SCREEN_WIDTH + x];
						particles[y * SCREEN_WIDTH + x] = temp;
					}
					//else if( (u8)(particles[(y + 1) * SCREEN_WIDTH + (x+1)] >> 16 ) == WATER )
					else if( x < SCREEN_WIDTH - 1 && (u8)(particles[(y + 1) * SCREEN_WIDTH + (x + 1)] >> 16 ) == WATER )
					{
						u64 temp = particles[(y + 1) * SCREEN_WIDTH + (x +1)] ;
						particles[(y + 1) * SCREEN_WIDTH + (x+1)] = particles[y * SCREEN_WIDTH + x];
						particles[y * SCREEN_WIDTH + x] = temp;
					}
					else if( x > 0 && (u8)(particles[(y + 1) * SCREEN_WIDTH + (x -1)] >> 16 ) == WATER )
					//else if( x < SCREEN_WIDTH - 1 && (u8)(particles[(y + 1) * SCREEN_WIDTH + (x + 1)] >> 16 ) == WATER )
					{
						u64 temp = particles[(y + 1) * SCREEN_WIDTH + (x -1)] ;
						particles[(y + 1) * SCREEN_WIDTH + (x-1)] = particles[y * SCREEN_WIDTH + x];
						particles[y * SCREEN_WIDTH + x] = temp;
					}
					else if( x < SCREEN_WIDTH - 1 && (u8)(particles[(y + 1) * SCREEN_WIDTH + (x + 1)] >> 16 ) == EMPTY )
					{
						particles[(y + 1) * SCREEN_WIDTH + (x+1)] = particles[y * SCREEN_WIDTH + x];
						init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
					}
					else if( x > 0 && (u8)(particles[(y + 1) * SCREEN_WIDTH + (x -1)] >> 16 ) == EMPTY )
					{
						particles[(y + 1) * SCREEN_WIDTH + (x -1 )] = particles[y * SCREEN_WIDTH + x];
						init_particle( particles, EMPTY, 0, BACKGROUND, x, y );
					}
				}
			}
		}
	}
	return;
}


u0 update_pixels( u32 *pixels, u64 * particles )
{
	for( i32 i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++ )
	{
		if( EMPTY == (u8)(particles[i] >> 16 ) )
			continue;
		u32 color = (u32)(particles[i] >> 32);
		pixels[i] = color;
	}
	return;
}

/*
u0 init_grain( Grain * grain, bool on, i32 x, i32 y, u32 color )
{
	grain->settled = false;
	grain->color = color;
	grain->on = on;
	grain->pos.x = x;
	grain->pos.y = y;
	return;
}


u0 update_grain( Grain * grain, u32 * pixels )
{
	i32 x = grain->pos.x;
	i32 y = grain->pos.y;
	if( y < SCREEN_HEIGHT - 1 )
	{
		if( pixels[ ( y + 1) * SCREEN_WIDTH + x] == BACKGROUND )
			grain->pos.y++;
		else if( x < SCREEN_WIDTH - 1 && pixels[ ( y + 1) * SCREEN_WIDTH + (x + 1)] == BACKGROUND )
		{
			grain->pos.y++;
			grain->pos.x++;
		}
		else if( x > 0 && pixels[ ( y + 1) * SCREEN_WIDTH + ( x -1 ) ] == BACKGROUND )
		{
			grain->pos.y++;
			grain->pos.x--;
		}
	}
	return;
}


u0 render_grain( Grain * grain, u32 * pixels )
{
	set_pixel( pixels, grain->pos.x, grain->pos.y, grain->color );
	return;
}
*/
