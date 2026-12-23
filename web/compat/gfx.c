/*
 * The SDL_gfx drawing functions used by Luola, for 32 bit surfaces.
 * SDL2_gfx draws only to renderers, while Luola needs to draw to surfaces.
 *
 * Luola is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <math.h>
#include <stdlib.h>
#include "SDL_gfxPrimitives.h"

static void blend(SDL_Surface *dst, int x, int y, Uint32 color, int alpha)
{
    const SDL_PixelFormat *f = dst->format;
    const SDL_Rect *clip = &dst->clip_rect;
    Uint32 *p, old;
    int r, g, b;

    if (x < clip->x || y < clip->y || x >= clip->x + clip->w || y >= clip->y + clip->h)
        return;
    p = (Uint32 *)((Uint8 *)dst->pixels + y * dst->pitch) + x;
    old = *p;
    r = (old >> f->Rshift) & 0xff;
    g = (old >> f->Gshift) & 0xff;
    b = (old >> f->Bshift) & 0xff;
    r += ((int)(color >> 24) - r) * alpha / 255;
    g += ((int)(color >> 16 & 0xff) - g) * alpha / 255;
    b += ((int)(color >> 8 & 0xff) - b) * alpha / 255;
    if (f->Amask) {
        int a = (old >> f->Ashift) & 0xff;
        a += (255 - a) * alpha / 255;
        *p = r << f->Rshift | g << f->Gshift | b << f->Bshift | (Uint32)a << f->Ashift;
    } else {
        *p = r << f->Rshift | g << f->Gshift | b << f->Bshift;
    }
}

int pixelColor(SDL_Surface *dst, int x, int y, Uint32 color)
{
    blend(dst, x, y, color, color & 0xff);
    return 0;
}

int lineColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color)
{
    int dx = abs(x2 - x1), dy = -abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1, sy = y1 < y2 ? 1 : -1;
    int err = dx + dy, e2;

    for (;;) {
        blend(dst, x1, y1, color, color & 0xff);
        if (x1 == x2 && y1 == y2)
            return 0;
        e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}

/* Antialiased line: each step along the major axis is shared between the
 * two nearest pixels on the minor axis. */
int aalineColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color)
{
    int alpha = color & 0xff;
    int dx = x2 - x1, dy = y2 - y1;
    int steep = abs(dy) > abs(dx);
    int steps = steep ? abs(dy) : abs(dx);
    int i;

    if (dx == 0 || dy == 0 || abs(dx) == abs(dy))
        return lineColor(dst, x1, y1, x2, y2, color);
    for (i = 0; i <= steps; i++) {
        double minor = steep ? x1 + (double)dx * i / steps : y1 + (double)dy * i / steps;
        int base = (int)floor(minor);
        int far = (int)((minor - base) * alpha);
        if (steep) {
            int y = y1 + (dy > 0 ? i : -i);
            blend(dst, base, y, color, alpha - far);
            blend(dst, base + 1, y, color, far);
        } else {
            int x = x1 + (dx > 0 ? i : -i);
            blend(dst, x, base, color, alpha - far);
            blend(dst, x, base + 1, color, far);
        }
    }
    return 0;
}

int boxColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color)
{
    const SDL_Rect *clip = &dst->clip_rect;
    int x, y, t;

    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    x1 = SDL_max(x1, clip->x);
    y1 = SDL_max(y1, clip->y);
    x2 = SDL_min(x2, clip->x + clip->w - 1);
    y2 = SDL_min(y2, clip->y + clip->h - 1);
    for (y = y1; y <= y2; y++)
        for (x = x1; x <= x2; x++)
            blend(dst, x, y, color, color & 0xff);
    return 0;
}

int boxRGBA(SDL_Surface *dst, int x1, int y1, int x2, int y2,
            Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    return boxColor(dst, x1, y1, x2, y2,
                    (Uint32)r << 24 | (Uint32)g << 16 | (Uint32)b << 8 | a);
}

int rectangleColor(SDL_Surface *dst, int x1, int y1, int x2, int y2, Uint32 color)
{
    int t;
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
    boxColor(dst, x1, y1, x2, y1, color);
    if (y2 > y1)
        boxColor(dst, x1, y2, x2, y2, color);
    if (y2 - y1 > 1) {
        boxColor(dst, x1, y1 + 1, x1, y2 - 1, color);
        if (x2 > x1)
            boxColor(dst, x2, y1 + 1, x2, y2 - 1, color);
    }
    return 0;
}
