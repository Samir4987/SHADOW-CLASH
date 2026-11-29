# SHADOW CLASH

A 2D side-view silhouette fighting game built with C++ and SDL3 for 32-bit Windows.

## Visual direction

- Pure black silhouette fighters
- Dark, atmospheric arenas
- Clear side-view combat
- Original characters, arenas, effects, and animations

## Technology

- **Language:** C++17
- **Rendering and input:** SDL3
- **Target:** Windows 32-bit (x86)
- **Initial window:** 960 × 540, resizable

## Current development status

The first offline combat prototype is now in the repository. It includes:

- A dark training arena and two silhouette fighters
- Player movement, jumping, and crouching
- Punch and kick attacks with different reach, damage, and recovery
- Blocking that reduces incoming damage when facing the opponent
- A basic AI opponent that approaches and attacks
- Health bars, knockback, round victory/defeat state, and restart

This is an early gameplay prototype, not the finished game. Character animation, polished combat balancing, menus, sound, progression, tournaments, and championship content remain on the roadmap.

## Controls (current prototype)

| Key | Action |
|---|---|
| A / D | Move left / right |
| W | Jump |
| S | Crouch |
| J | Punch |
| K | Kick |
| L | Block |
| Enter | Restart after a round ends |
| Escape | Quit |

## Development roadmap

The game is being developed offline-first, in this order:

1. Refine the core fighting engine, controls, hit detection, and combat feel
2. Improve fighter movement and add proper animation states
3. Expand AI opponents and normal fights
4. Add local player progression: XP, levels, attributes, and unlocks
5. Add offline tournaments with AI-controlled opponents
6. Add the offline World Championship
7. Polish, performance checks, and Windows executable packaging
8. Optional same-Wi-Fi LAN multiplayer, only after the complete single-player game is playable

**No paid servers or online accounts are required for the planned single-player game. LAN multiplayer is deferred until after the main game is finished.**

## Build

The project requires the SDL3 development package for **32-bit MinGW-w64**.

With the SDL3 headers and import library available, a basic MinGW build command is:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -I<SDL3_INCLUDE> src/main.cpp -L<SDL3_LIB> -lSDL3 -o SHADOW-CLASH.exe
```

Replace `<SDL3_INCLUDE>` and `<SDL3_LIB>` with the actual paths on your computer. Put the matching 32-bit `SDL3.dll` beside the executable before running it.

## Project principles

- Keep the game lightweight for older 32-bit PCs.
- Prefer original or properly licensed assets.
- Keep gameplay readable and responsive.
- Build and test the offline game before starting multiplayer work.
