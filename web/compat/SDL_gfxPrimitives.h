/* The SDL_gfx drawing functions used by Luola. Colors are 0xRRGGBBAA. */
#ifndef LUOLA_COMPAT_GFX_H
#define LUOLA_COMPAT_GFX_H

#include "SDL.h"

int pixelColor(SDL_Surface *dst, int x, int y, Uint32 color);
int lineColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color);
int aalineColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color);
int rectangleColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color);
int boxColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color);
int boxRGBA(SDL_Surface *dst, int x1, int y1, int x2, int y2,
            Uint8 r, Uint8 g, Uint8 b, Uint8 a);

#endif
