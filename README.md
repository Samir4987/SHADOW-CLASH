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

The offline combat prototype now includes a main menu, controls screen, pause menu, dark training arena, silhouette fighters, movement, jumping, crouching, punch and kick attacks, blocking, an energy-based special attack, a short invulnerability dodge, a basic AI opponent, health bars, knockback, and round restart.

This is still an early gameplay prototype, not the finished game. Character selection, improved character animation, polished combat balancing, sound, progression, tournaments, and championship content remain on the roadmap.

## Controls (current prototype)

| Key | Action |
|---|---|
| A / D | Move left / right |
| W | Jump |
| S | Crouch |
| Z | Punch |
| X | Kick |
| C | Block |
| F | Special attack (uses energy) |
| V | Dodge (brief evasion) |
| H | Confirm menu choice / restart after a round |
| M | Pause during a fight / resume from pause |
| Up / Down | Navigate menus |
| Enter | Confirm menu choice |
| G | Quit |
| Escape | Pause during a fight / resume from pause |

## Development roadmap

The game is being developed offline-first: refine combat and controls, improve animation, expand AI fights, add local XP and leveling, add offline tournaments and the World Championship, then polish and package the Windows executable. Optional same-Wi-Fi LAN multiplayer comes only after the complete single-player game is playable.

**No paid servers or online accounts are required for the planned single-player game.**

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
