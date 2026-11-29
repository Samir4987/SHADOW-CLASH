#include <SDL3/SDL.h>
#include <cstdio>

namespace {
constexpr int WINDOW_WIDTH = 960;
constexpr int WINDOW_HEIGHT = 540;

void set_color(SDL_Renderer* renderer, Uint8 red, Uint8 green, Uint8 blue, Uint8 alpha = 255) {
    SDL_SetRenderDrawColor(renderer, red, green, blue, alpha);
}

void draw_fighter(SDL_Renderer* renderer, float x, float y, bool facing_right) {
    // Temporary block-out silhouette. Replace with sprite animation later.
    set_color(renderer, 5, 6, 10);

    SDL_FRect head = {x + 20.0f, y, 28.0f, 28.0f};
    SDL_RenderFillRect(renderer, &head);

    SDL_FRect torso = {x + 14.0f, y + 27.0f, 40.0f, 66.0f};
    SDL_RenderFillRect(renderer, &torso);

    SDL_FRect rear_arm = {x + (facing_right ? 2.0f : 48.0f), y + 36.0f, 18.0f, 48.0f};
    SDL_RenderFillRect(renderer, &rear_arm);

    SDL_FRect front_arm = {x + (facing_right ? 47.0f : 1.0f), y + 34.0f, 18.0f, 45.0f};
    SDL_RenderFillRect(renderer, &front_arm);

    SDL_FRect rear_leg = {x + 17.0f, y + 88.0f, 17.0f, 58.0f};
    SDL_RenderFillRect(renderer, &rear_leg);

    SDL_FRect front_leg = {x + 36.0f, y + 88.0f, 17.0f, 58.0f};
    SDL_RenderFillRect(renderer, &front_leg);
}

void draw_arena(SDL_Renderer* renderer) {
    // Dark dusk sky and a simple training-ground floor.
    set_color(renderer, 20, 22, 35);
    SDL_RenderClear(renderer);

    set_color(renderer, 34, 36, 49);
    SDL_FRect far_wall = {0.0f, 300.0f, static_cast<float>(WINDOW_WIDTH), 110.0f};
    SDL_RenderFillRect(renderer, &far_wall);

    set_color(renderer, 13, 14, 20);
    SDL_FRect floor = {0.0f, 410.0f, static_cast<float>(WINDOW_WIDTH), 130.0f};
    SDL_RenderFillRect(renderer, &floor);

    set_color(renderer, 72, 73, 84);
    SDL_RenderLine(renderer, 0.0f, 410.0f, static_cast<float>(WINDOW_WIDTH), 410.0f);
}
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "SHADOW CLASH - Development Build",
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_RESIZABLE
    );

    if (window == nullptr) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN &&
                       event.key.scancode == SDL_SCANCODE_ESCAPE) {
                running = false;
            }
        }

        draw_arena(renderer);
        draw_fighter(renderer, 250.0f, 260.0f, true);
        draw_fighter(renderer, 650.0f, 260.0f, false);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
