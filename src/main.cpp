#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace {
constexpr int WINDOW_WIDTH = 960;
constexpr int WINDOW_HEIGHT = 540;
constexpr float FLOOR_Y = 410.0f;
constexpr float FIGHTER_WIDTH = 62.0f;
constexpr float MOVE_SPEED = 260.0f;
constexpr float GRAVITY = 1500.0f;
constexpr float JUMP_SPEED = 590.0f;
constexpr float PUNCH_COOLDOWN = 0.34f;
constexpr float KICK_COOLDOWN = 0.58f;
constexpr float SPECIAL_COST = 35.0f;
constexpr float SPECIAL_COOLDOWN = 1.0f;
constexpr float DODGE_DURATION = 0.22f;
constexpr float DODGE_COOLDOWN = 0.85f;
constexpr float DODGE_SPEED = 520.0f;

struct Fighter {
    float x = 0.0f;
    float y = 0.0f;
    float velocity_y = 0.0f;
    float health = 100.0f;
    float attack_timer = 0.0f;
    float cooldown = 0.0f;
    float hurt_timer = 0.0f;
    float special_energy = 100.0f;
    float dodge_timer = 0.0f;
    float dodge_cooldown = 0.0f;
    float special_cooldown = 0.0f;
    bool facing_right = true;
    bool grounded = true;
    bool crouching = false;
    bool blocking = false;
    bool attacking = false;
    bool kick = false;
    bool attack_hit = false;
    bool special = false;
    bool dodging = false;
};

void set_color(SDL_Renderer* renderer, Uint8 r, Uint8 g, Uint8 b, Uint8 a = 255) {
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}

void fill_rect(SDL_Renderer* renderer, float x, float y, float w, float h) {
    if (w < 0.0f) { x += w; w = -w; }
    if (h < 0.0f) { y += h; h = -h; }
    const SDL_FRect rect{x, y, w, h};
    SDL_RenderFillRect(renderer, &rect);
}

void draw_arena(SDL_Renderer* renderer) {
    set_color(renderer, 17, 19, 31);
    SDL_RenderClear(renderer);

    // Distant architecture and moonlit opening.
    set_color(renderer, 28, 31, 47);
    fill_rect(renderer, 0.0f, 235.0f, 960.0f, 175.0f);
    set_color(renderer, 48, 51, 66);
    fill_rect(renderer, 110.0f, 155.0f, 8.0f, 255.0f);
    fill_rect(renderer, 842.0f, 155.0f, 8.0f, 255.0f);
    fill_rect(renderer, 80.0f, 150.0f, 800.0f, 7.0f);

    set_color(renderer, 12, 13, 19);
    fill_rect(renderer, 0.0f, FLOOR_Y, 960.0f, 130.0f);
    set_color(renderer, 78, 80, 91);
    SDL_RenderLine(renderer, 0.0f, FLOOR_Y, 960.0f, FLOOR_Y);

    // Floor markings add depth without expensive textures.
    set_color(renderer, 29, 31, 40);
    for (int x = 80; x < 960; x += 160) {
        SDL_RenderLine(renderer, static_cast<float>(x), FLOOR_Y + 1.0f,
                       static_cast<float>(x - 35), 540.0f);
    }
}

void draw_fighter(SDL_Renderer* renderer, const Fighter& fighter, bool player) {
    const float body_height = fighter.crouching ? 78.0f : 116.0f;
    const float base_y = fighter.y + (116.0f - body_height);
    const float center = fighter.x + FIGHTER_WIDTH * 0.5f;
    const float direction = fighter.facing_right ? 1.0f : -1.0f;
    const Uint8 shade = fighter.hurt_timer > 0.0f ? 105 : 3;
    set_color(renderer, shade, shade, shade);

    // Legs.
    if (fighter.crouching) {
        fill_rect(renderer, fighter.x + 8.0f, base_y + 56.0f, 27.0f, 18.0f);
        fill_rect(renderer, fighter.x + 32.0f, base_y + 61.0f, 25.0f, 13.0f);
    } else {
        fill_rect(renderer, fighter.x + 10.0f, base_y + 72.0f, 18.0f, 44.0f);
        fill_rect(renderer, fighter.x + 35.0f, base_y + 72.0f, 18.0f, 44.0f);
    }

    // Torso and head.
    fill_rect(renderer, center - 19.0f, base_y + 29.0f, 38.0f, 49.0f);
    fill_rect(renderer, center - 14.0f, base_y + 2.0f, 28.0f, 29.0f);

    // Arms change shape while attacking or guarding.
    if (fighter.blocking) {
        fill_rect(renderer, center + direction * 5.0f - 5.0f, base_y + 25.0f, 13.0f, 40.0f);
        fill_rect(renderer, center - direction * 12.0f - 5.0f, base_y + 34.0f, 13.0f, 32.0f);
    } else if (fighter.attacking && fighter.special) {
        fill_rect(renderer, center + direction * 10.0f, base_y + 32.0f, direction * 52.0f, 18.0f);
        fill_rect(renderer, center - direction * 20.0f, base_y + 39.0f, 14.0f, 30.0f);
    } else if (fighter.attacking && !fighter.kick) {
        fill_rect(renderer, center + direction * 12.0f, base_y + 37.0f, direction * 35.0f, 12.0f);
        fill_rect(renderer, center - direction * 20.0f, base_y + 39.0f, 14.0f, 30.0f);
    } else {
        fill_rect(renderer, center + direction * 13.0f, base_y + 38.0f, 13.0f, 34.0f);
        fill_rect(renderer, center - direction * 25.0f, base_y + 38.0f, 13.0f, 34.0f);
    }

    if (fighter.attacking && fighter.kick) {
        fill_rect(renderer, center + direction * 14.0f, base_y + 76.0f, direction * 43.0f, 13.0f);
    }

    if (fighter.dodging) {
        set_color(renderer, 95, 105, 125, 100);
        fill_rect(renderer, fighter.x - 12.0f, base_y + 18.0f, FIGHTER_WIDTH + 24.0f, 74.0f);
    }

    // Small ground shadow.
    set_color(renderer, 5, 6, 10, 150);
    fill_rect(renderer, fighter.x - 8.0f, FLOOR_Y - 2.0f, 78.0f, 5.0f);

    (void)player;
}

void draw_health_bar(SDL_Renderer* renderer, float x, float y, float health, bool right_aligned) {
    constexpr float width = 340.0f;
    constexpr float height = 18.0f;
    set_color(renderer, 5, 6, 10);
    fill_rect(renderer, x, y, width, height);
    set_color(renderer, 70, 28, 34);
    fill_rect(renderer, x + 2.0f, y + 2.0f, width - 4.0f, height - 4.0f);

    const float inner_width = (width - 4.0f) * std::clamp(health, 0.0f, 100.0f) / 100.0f;
    set_color(renderer, health > 35.0f ? 175 : 205, health > 35.0f ? 190 : 75, health > 35.0f ? 185 : 65);
    const float bar_x = right_aligned ? x + width - 2.0f - inner_width : x + 2.0f;
    fill_rect(renderer, bar_x, y + 2.0f, inner_width, height - 4.0f);
}

void start_attack(Fighter& fighter, bool is_kick) {
    if (fighter.cooldown > 0.0f || fighter.hurt_timer > 0.0f || fighter.attacking) {
        return;
    }
    fighter.attacking = true;
    fighter.kick = is_kick;
    fighter.special = false;
    fighter.attack_hit = false;
    fighter.attack_timer = is_kick ? 0.38f : 0.24f;
    fighter.cooldown = is_kick ? KICK_COOLDOWN : PUNCH_COOLDOWN;
}

void start_special(Fighter& fighter) {
    if (fighter.special_energy < SPECIAL_COST || fighter.special_cooldown > 0.0f ||
        fighter.hurt_timer > 0.0f || fighter.attacking || fighter.dodging) {
        return;
    }
    fighter.special_energy -= SPECIAL_COST;
    fighter.special_cooldown = SPECIAL_COOLDOWN;
    fighter.attacking = true;
    fighter.kick = false;
    fighter.special = true;
    fighter.attack_hit = false;
    fighter.attack_timer = 0.52f;
}

void start_dodge(Fighter& fighter) {
    if (fighter.dodge_cooldown > 0.0f || fighter.hurt_timer > 0.0f ||
        fighter.attacking || fighter.blocking || !fighter.grounded) {
        return;
    }
    fighter.dodging = true;
    fighter.dodge_timer = DODGE_DURATION;
    fighter.dodge_cooldown = DODGE_COOLDOWN;
}

void update_fighter_timers(Fighter& fighter, float dt) {
    fighter.cooldown = std::max(0.0f, fighter.cooldown - dt);
    fighter.hurt_timer = std::max(0.0f, fighter.hurt_timer - dt);
    fighter.dodge_cooldown = std::max(0.0f, fighter.dodge_cooldown - dt);
    fighter.special_cooldown = std::max(0.0f, fighter.special_cooldown - dt);
    fighter.special_energy = std::min(100.0f, fighter.special_energy + 5.0f * dt);
    if (fighter.dodging) {
        fighter.dodge_timer -= dt;
        if (fighter.dodge_timer <= 0.0f) fighter.dodging = false;
    }
    if (fighter.attacking) {
        fighter.attack_timer -= dt;
        if (fighter.attack_timer <= 0.0f) {
            fighter.attacking = false;
        }
    }
}

void apply_physics(Fighter& fighter, float dt) {
    if (!fighter.grounded) {
        fighter.velocity_y += GRAVITY * dt;
        fighter.y += fighter.velocity_y * dt;
        if (fighter.y >= FLOOR_Y - 116.0f) {
            fighter.y = FLOOR_Y - 116.0f;
            fighter.velocity_y = 0.0f;
            fighter.grounded = true;
        }
    }
}

bool attack_connects(const Fighter& attacker, const Fighter& defender) {
    if (!attacker.attacking || attacker.attack_hit || defender.hurt_timer > 0.0f || defender.dodging) {
        return false;
    }

    const float attacker_center = attacker.x + FIGHTER_WIDTH * 0.5f;
    const float defender_center = defender.x + FIGHTER_WIDTH * 0.5f;
    const float distance = std::fabs(attacker_center - defender_center);
    const float reach = attacker.special ? 142.0f : (attacker.kick ? 112.0f : 88.0f);
    const bool in_front = attacker.facing_right
        ? defender_center > attacker_center
        : defender_center < attacker_center;
    const bool vertical_overlap = std::fabs(attacker.y - defender.y) < 58.0f;
    return in_front && distance <= reach && vertical_overlap;
}

void resolve_attack(Fighter& attacker, Fighter& defender) {
    if (!attack_connects(attacker, defender)) {
        return;
    }

    attacker.attack_hit = true;
    const float damage = attacker.special ? 23.0f : (attacker.kick ? 13.0f : 8.0f);
    if (defender.blocking && defender.facing_right != attacker.facing_right) {
        defender.health = std::max(0.0f, defender.health - damage * 0.20f);
        defender.hurt_timer = 0.08f;
    } else {
        defender.health = std::max(0.0f, defender.health - damage);
        defender.hurt_timer = 0.22f;
        defender.x += attacker.facing_right ? 18.0f : -18.0f;
    }
}

void reset_round(Fighter& player, Fighter& enemy) {
    player = Fighter{};
    player.x = 245.0f;
    player.y = FLOOR_Y - 116.0f;
    player.facing_right = true;

    enemy = Fighter{};
    enemy.x = 655.0f;
    enemy.y = FLOOR_Y - 116.0f;
    enemy.facing_right = false;
}

void draw_round_end(SDL_Renderer* renderer, bool player_won) {
    set_color(renderer, 0, 0, 0, 175);
    fill_rect(renderer, 0.0f, 0.0f, 960.0f, 540.0f);
    set_color(renderer, player_won ? 105 : 115, player_won ? 190 : 90, player_won ? 145 : 90);
    fill_rect(renderer, 355.0f, 235.0f, 250.0f, 8.0f);
    fill_rect(renderer, 355.0f, 297.0f, 250.0f, 8.0f);
    fill_rect(renderer, 355.0f, 243.0f, 8.0f, 54.0f);
    fill_rect(renderer, 597.0f, 243.0f, 8.0f, 54.0f);
    // A simple emblem communicates the result without requiring a font asset.
    fill_rect(renderer, 462.0f, 253.0f, 36.0f, 36.0f);
}
}

int main(int, char**) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "SHADOW CLASH - First Combat Prototype",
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

    Fighter player;
    Fighter enemy;
    reset_round(player, enemy);

    bool running = true;
    bool round_over = false;
    bool player_won = false;
    Uint64 previous_ticks = SDL_GetTicks();
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            } else if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
                if (event.key.scancode == SDL_SCANCODE_G || event.key.scancode == SDL_SCANCODE_ESCAPE) {
                    running = false;
                } else if (!round_over) {
                    if (event.key.scancode == SDL_SCANCODE_F) {
                        start_special(player);
                    } else if (event.key.scancode == SDL_SCANCODE_V) {
                        start_dodge(player);
                    } else if (event.key.scancode == SDL_SCANCODE_Z) {
                        start_attack(player, false);
                    } else if (event.key.scancode == SDL_SCANCODE_X) {
                        start_attack(player, true);
                    } else if (event.key.scancode == SDL_SCANCODE_W && player.grounded) {
                        player.velocity_y = -JUMP_SPEED;
                        player.grounded = false;
                    }
                } else if (event.key.scancode == SDL_SCANCODE_H) {
                    reset_round(player, enemy);
                    round_over = false;
                }
            }
        }

        const Uint64 now = SDL_GetTicks();
        float dt = static_cast<float>(now - previous_ticks) / 1000.0f;
        previous_ticks = now;
        dt = std::clamp(dt, 0.0f, 0.033f);

        const bool* keys = SDL_GetKeyboardState(nullptr);
        if (!round_over) {
            update_fighter_timers(player, dt);
            update_fighter_timers(enemy, dt);

            player.blocking = keys[SDL_SCANCODE_C] && !player.attacking && !player.dodging;
            player.crouching = keys[SDL_SCANCODE_S] && player.grounded && !player.blocking;

            if (!player.attacking && !player.blocking && !player.dodging && player.hurt_timer <= 0.0f) {
                if (keys[SDL_SCANCODE_A]) {
                    player.x -= MOVE_SPEED * dt;
                }
                if (keys[SDL_SCANCODE_D]) {
                    player.x += MOVE_SPEED * dt;
                }
            }

            // Simple opponent AI: approach, guard occasionally, and attack at close range.
            const float player_center = player.x + FIGHTER_WIDTH * 0.5f;
            const float enemy_center = enemy.x + FIGHTER_WIDTH * 0.5f;
            const float distance = std::fabs(player_center - enemy_center);
            enemy.facing_right = player_center > enemy_center;
            player.facing_right = player_center > enemy_center ? false : true;

            enemy.blocking = false;
            enemy.crouching = false;
            if (!enemy.attacking && enemy.hurt_timer <= 0.0f) {
                if (distance > 78.0f) {
                    enemy.x += (enemy.facing_right ? 1.0f : -1.0f) * 125.0f * dt;
                } else if (enemy.cooldown <= 0.0f) {
                    start_attack(enemy, distance < 72.0f);
                }
            }

            if (player.dodging) player.x += (player.facing_right ? 1.0f : -1.0f) * DODGE_SPEED * dt;

            apply_physics(player, dt);
            apply_physics(enemy, dt);

            player.x = std::clamp(player.x, 12.0f, 886.0f);
            enemy.x = std::clamp(enemy.x, 12.0f, 886.0f);

            // Keep fighters from occupying the same space.
            const float separation = (player.x + FIGHTER_WIDTH) - enemy.x;
            if (separation > 0.0f) {
                const float push = separation * 0.5f;
                player.x -= push;
                enemy.x += push;
            }

            resolve_attack(player, enemy);
            resolve_attack(enemy, player);

            if (player.health <= 0.0f || enemy.health <= 0.0f) {
                round_over = true;
                player_won = enemy.health <= 0.0f;
            }
        }

        draw_arena(renderer);
        draw_health_bar(renderer, 48.0f, 35.0f, player.health, false);
        draw_health_bar(renderer, 572.0f, 35.0f, enemy.health, true);
        set_color(renderer, 5, 6, 10);
        fill_rect(renderer, 48.0f, 59.0f, 180.0f, 8.0f);
        set_color(renderer, 62, 111, 175);
        fill_rect(renderer, 49.0f, 60.0f, 178.0f * player.special_energy / 100.0f, 6.0f);
        draw_fighter(renderer, player, true);
        draw_fighter(renderer, enemy, false);
        if (round_over) {
            draw_round_end(renderer, player_won);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(8);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
