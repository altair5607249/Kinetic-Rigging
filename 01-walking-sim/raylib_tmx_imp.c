/* because raylib-tmx.h is written in C, the void* pointer conversions are being rejected by C++,
so this is just a weird workaround*/

#define RAYLIB_TMX_IMPLEMENTATION //unlocks the functions' bodies (aka their definitions)
#include "raylib-tmx.h"