/*
 * SDL 1.2 API surface used by Luola, implemented on top of SDL 2.
 *
 * Luola is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef LUOLA_COMPAT_SDL_H
#define LUOLA_COMPAT_SDL_H

#include <SDL2/SDL.h>

/* Key names that changed between SDL 1.2 and 2 */
typedef SDL_Keycode SDLKey;
#define SDLK_KP1 SDLK_KP_1
#define SDLK_KP2 SDLK_KP_2
#define SDLK_KP4 SDLK_KP_4
#define SDLK_KP5 SDLK_KP_5
#define SDLK_KP6 SDLK_KP_6
#define SDLK_KP8 SDLK_KP_8

/* Constants removed from SDL 2 */
#define SDL_NOEVENT SDL_FIRSTEVENT
#define SDL_FULLSCREEN 0
#define SDL_SRCCOLORKEY 0x1000
#define SDL_SRCALPHA 0x10000
#define SDL_LOGPAL 1
#define SDL_DEFAULT_REPEAT_DELAY 500
#define SDL_DEFAULT_REPEAT_INTERVAL 30

SDL_Surface *compat_SetVideoMode(int w, int h, int bpp, Uint32 flags);
void compat_UpdateRects(SDL_Surface *surface, int count, SDL_Rect *rects);
void compat_UpdateRect(SDL_Surface *surface, int x, int y, int w, int h);
void compat_ToggleFullScreen(void);
SDL_Surface *compat_DisplayFormat(SDL_Surface *surface);
SDL_Surface *compat_DisplayFormatAlpha(SDL_Surface *surface);
int compat_SetColorKey(SDL_Surface *surface, Uint32 flags, Uint32 key);
int compat_SetAlpha(SDL_Surface *surface, Uint32 flags, Uint8 alpha);
int compat_SetColors(SDL_Surface *surface, const SDL_Color *colors, int first, int count);
void compat_EnableKeyRepeat(int delay, int interval);
int compat_PollEvent(SDL_Event *event);
int compat_WaitEvent(SDL_Event *event);
const SDL_version *compat_Linked_Version(void);

#define SDL_SetVideoMode compat_SetVideoMode
#define SDL_UpdateRects compat_UpdateRects
#define SDL_UpdateRect compat_UpdateRect
#define SDL_WM_ToggleFullScreen(surface) compat_ToggleFullScreen()
#define SDL_WM_SetCaption(title, icon) ((void)0)
#define SDL_DisplayFormat compat_DisplayFormat
#define SDL_DisplayFormatAlpha compat_DisplayFormatAlpha
#define SDL_SetColorKey compat_SetColorKey
#define SDL_SetAlpha compat_SetAlpha
#define SDL_SetColors compat_SetColors
#define SDL_SetPalette(surface, flags, colors, first, count) \
    compat_SetColors(surface, colors, first, count)
#define SDL_EnableKeyRepeat compat_EnableKeyRepeat
#define SDL_PollEvent compat_PollEvent
#define SDL_WaitEvent compat_WaitEvent
#define SDL_Linked_Version compat_Linked_Version
#define SDL_JoystickName SDL_JoystickNameForIndex

#endif
