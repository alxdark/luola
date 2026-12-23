# Luola for the browser

A WebAssembly build of Luola 1.3.2. It compiles the original C source with
[Emscripten](https://emscripten.org) and SDL 2.

## Building

With `emcc` on the PATH (built with Emscripten 7.0.5):

    make -C web -j4
    make -C web serve      # http://localhost:8080

To host it, run `make -C web site` and copy `web/dist/` to any static web
server, at any path. Pushes are deployed to Cloudflare Pages by
`.github/workflows/deploy.yml`. Levels, graphics and sounds are inside `luola.wasm`.

## How it works

- `compat/SDL.h`, `compat/sdl12.c`: the parts of the SDL 1.2 API that Luola
  uses, on top of SDL 2.
- `compat/gfx.c`: the SDL_gfx drawing functions that Luola uses.
- `pre.js`: keeps `~/.luola` (saved settings) in the browser's IndexedDB.
- `index.html`: the page around the game.
- Emscripten's Asyncify lets the game's blocking loops yield to the browser.

## Changes to the game (December 2026)

For the browser only:

- Weapon 2 defaults to Space (player 1) and `/` (player 2) instead of the Ctrl
  keys, because Ctrl+W closes the browser tab.
- Sound effects are on by default, with a larger audio buffer.
- F11 screenshots are disabled.

For SDL 2 and current compilers:

- Key event types no longer pass through a `Uint8`, which cannot hold them.
- `pilot.c` reads the color key through SDL; `pilot.h` declares a type rather
  than a variable in every file; `PATH_MAX` comes from `limits.h`.

Bugs fixed in the original code:

- Reads outside the level map in `hit_solid_line`, `touch_wall`,
  `is_explosive` and falling icicles.
- `same_team` read outside its array for objects without an owner.
- Objects stopped by terrain or the level edge used x as their y coordinate.
- The game used a full CPU core while paused.
- The team list in the tie game message was built with overlapping buffers.
- Joystick release events in menus had an uninitialized type.

## Not included

Music: Luola ships with none, and there is no way to add your own here.

## License

GNU General Public License, version 2 or later, like Luola itself. See
`COPYING`. Luola is copyright 2001-2006 Calle Laakkonen.
