#include "include/colors.h"

u0 set_pixel( u32 * pixels, i32 x, i32 y, u32 color )
{
	pixels[y * SCREEN_WIDTH + x] = color;
	return;
}
