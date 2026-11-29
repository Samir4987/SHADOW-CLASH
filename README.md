# SHADOW CLASH

A 2D side-view silhouette fighting game built with C++ and SDL3 for 32-bit Windows.

## Visual direction

- Pure black silhouette fighters
- Dark, atmospheric arenas
- Clear side-view combat
- Original characters, arenas, effects, and animations

## Technology

- **Language:** C++
- **Rendering and input:** SDL3
- **Target:** Windows 32-bit (x86)
- **Initial window:** 960 × 540, resizable

## Current development status

The repository currently contains the first SDL3 prototype:

- Creates a game window and renderer
- Draws a placeholder arena
- Draws two temporary silhouette fighter block-outs
- Closes with the window close button or **Escape**

This is an engine/rendering scaffold, not a playable fighting game yet. Movement, animation, combat, menus, sound, and progression will be developed next.

## Build

The project requires the SDL3 development package for **32-bit MinGW-w64**.

With the SDL3 headers and import library available, a basic MinGW build command is:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -I<SDL3_INCLUDE> src/main.cpp -L<SDL3_LIB> -lSDL3 -o SHADOW-CLASH.exe
```

Replace `<SDL3_INCLUDE>` and `<SDL3_LIB>` with the actual paths on your computer. Put the matching 32-bit `SDL3.dll` beside the executable before running it.

## Controls (prototype)

- **Escape:** Quit

## Project principles

- Keep the game lightweight for older 32-bit PCs.
- Prefer original or properly licensed assets.
- Keep gameplay readable and responsive.
