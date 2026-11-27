#ifndef COLORS_H
#define COLORS_H

#include "sys/global.h"
#include "app_info.h"

//These colors are useful for syntax highlighting, interface components, charts, and other visual elements.


//Color	Bright HEX	Neutral HEX	Faded HEX


#define BACKGROUND	0x282828FF

// Bright
#define BRIGHT_RED	0xFB4934FF
#define BRIGHT_GREEN 	0xFFB8BB26
#define BRIGHT_YELLOW 0xFABD2FFF
#define BRIGHT_BLUE 0x83A598FF
#define BRIGHT_PURPLE 0xD3869BFF
#define BRIGHT_AQUA 0x8EC07CFF
#define BRIGHT_ORANGE 0xFE8019FF

// Neutral
#define NEUTRAL_RED 0xCC241DFF
#define NEUTRAL_GREEN 0x98971AFF
#define NEUTRAL_YELLOW 0xD79921FF
#define NEUTRAL_BLUE 0x458588FF
#define NEUTRAL_PURPLE 0xB16286FF
#define NEUTRA_AQUA 0x689D6AFF
#define NEUTRAL_ORANGE 0xD65D0EFF
// Faded
#define FADED_RED 0x9D0006FF
#define FADED_GREEN 0x79740EFF
#define FADED_YELLOW 0xB57614FF
#define FADED_BLUE 0x076678FF
#define FADED_PURPLE 0x8F3F71FF
#define FADED_AQUA 0x427B58FF
#define FADED_ORANGE 0xAF3A03FF


u0 set_pixel( u32 * pixels, i32 x, i32 y, u32 color );
#endif
