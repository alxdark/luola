/*
 * SDL 1.2 API surface used by Luola, implemented on top of SDL 2.
 *
 * Luola is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <SDL2/SDL.h>
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#define SRCCOLORKEY 0x1000
#define SRCALPHA 0x10000

static SDL_Window *window;
static SDL_Surface *framebuffer;
static int key_repeat;

/* The game draws into its own XRGB8888 surface, which is copied to the
 * window on update. */
SDL_Surface *compat_SetVideoMode(int w, int h, int bpp, Uint32 flags)
{
    (void)flags;
    window = SDL_CreateWindow("Luola", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, w, h, 0);
    if (!window)
        return NULL;
    SDL_StopTextInput();
    SDL_EventState(SDL_MOUSEMOTION, SDL_IGNORE);
    framebuffer = SDL_CreateRGBSurface(0, w, h, bpp, 0xff0000, 0xff00, 0xff, 0);
    if (framebuffer)
        SDL_SetSurfaceBlendMode(framebuffer, SDL_BLENDMODE_NONE);
    return framebuffer;
}

void compat_UpdateRects(SDL_Surface *surface, int count, SDL_Rect *rects)
{
    (void)count;
    (void)rects;
    SDL_BlitSurface(surface, NULL, SDL_GetWindowSurface(window), NULL);
    SDL_UpdateWindowSurface(window);
}

void compat_UpdateRect(SDL_Surface *surface, int x, int y, int w, int h)
{
    (void)x; (void)y; (void)w; (void)h;
    compat_UpdateRects(surface, 0, NULL);
}

void compat_ToggleFullScreen(void)
{
#ifdef __EMSCRIPTEN__
    EM_ASM({ if (Module.toggleFullscreen) Module.toggleFullscreen(); });
#else
    Uint32 on = SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN_DESKTOP;
    SDL_SetWindowFullscreen(window, on ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
#endif
}

SDL_Surface *compat_DisplayFormat(SDL_Surface *surface)
{
    return SDL_ConvertSurface(surface, framebuffer->format, 0);
}

SDL_Surface *compat_DisplayFormatAlpha(SDL_Surface *surface)
{
    return SDL_ConvertSurfaceFormat(surface, SDL_PIXELFORMAT_ARGB8888, 0);
}

/* RLE acceleration is never enabled: SDL 2 discards the pixels of RLE
 * surfaces, and Luola accesses them directly. */
int compat_SetColorKey(SDL_Surface *surface, Uint32 flags, Uint32 key)
{
    return SDL_SetColorKey(surface, (flags & SRCCOLORKEY) ? SDL_TRUE : SDL_FALSE, key);
}

/* SDL 1.2 ignores surface alpha when the surface has an alpha channel */
int compat_SetAlpha(SDL_Surface *surface, Uint32 flags, Uint8 alpha)
{
    if (!(flags & SRCALPHA))
        return SDL_SetSurfaceBlendMode(surface, SDL_BLENDMODE_NONE);
    SDL_SetSurfaceBlendMode(surface, SDL_BLENDMODE_BLEND);
    return SDL_SetSurfaceAlphaMod(surface, surface->format->Amask ? 255 : alpha);
}

/* SDL 1.2 palettes have no alpha, so entries are always made opaque */
int compat_SetColors(SDL_Surface *surface, const SDL_Color *colors, int first, int count)
{
    SDL_Color opaque[256];
    int i;
    if (count > 256)
        count = 256;
    for (i = 0; i < count; i++) {
        opaque[i] = colors[i];
        opaque[i].a = SDL_ALPHA_OPAQUE;
    }
    return SDL_SetPaletteColors(surface->format->palette, opaque, first, count) == 0;
}

void compat_EnableKeyRepeat(int delay, int interval)
{
    (void)interval;
    key_repeat = delay != 0;
}

/* Find the device index of a joystick, which is what SDL 1.2 events carry */
static int joystick_index(SDL_JoystickID id)
{
    int i;
    for (i = 0; i < SDL_NumJoysticks(); i++)
        if (SDL_JoystickGetDeviceInstanceID(i) == id)
            return i;
    return -1;
}

/* Adapt an SDL 2 event. Returns 0 if the game should not see it. */
static int translate_event(SDL_Event *event)
{
    switch (event->type) {
    case SDL_KEYDOWN:
        return key_repeat || !event->key.repeat;
    case SDL_JOYDEVICEADDED:
        /* Browsers reveal gamepads only once a button is pressed */
        SDL_JoystickOpen(event->jdevice.which);
        return 0;
    case SDL_JOYAXISMOTION:
        event->jaxis.which = joystick_index(event->jaxis.which);
        return 1;
    case SDL_JOYBUTTONDOWN:
    case SDL_JOYBUTTONUP:
        event->jbutton.which = joystick_index(event->jbutton.which);
        return 1;
    case SDL_QUIT:
    case SDL_KEYUP:
        return 1;
    default:
        return 0;
    }
}

int compat_PollEvent(SDL_Event *event)
{
    while (SDL_PollEvent(event))
        if (translate_event(event))
            return 1;
    return 0;
}

int compat_WaitEvent(SDL_Event *event)
{
    while (!compat_PollEvent(event))
        SDL_Delay(10);
    return 1;
}

const SDL_version *compat_Linked_Version(void)
{
    static SDL_version version;
    SDL_GetVersion(&version);
    return &version;
}
