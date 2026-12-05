#include "jumpable_enemy.hpp"

namespace biv {

JumpableEnemy::JumpableEnemy(const Coord& top_left, const int width, const int height)
    : RectMapMovableAdapter(top_left, width, height) {
    vspeed = 0;
    hspeed = 0;
}

Rect JumpableEnemy::get_rect() const noexcept {
    return {top_left, width, height};
}

Speed JumpableEnemy::get_speed() const noexcept {
    return {vspeed, hspeed};
}

void JumpableEnemy::process_horizontal_static_collision(Rect* obj) noexcept {
}

void JumpableEnemy::process_mario_collision(Collisionable* mario) noexcept {
    if (mario->get_speed().v > 0 && mario->get_speed().v != V_ACCELERATION) {
        kill();
    } else {
        mario->kill();
    }
}

void JumpableEnemy::process_vertical_static_collision(Rect* obj) noexcept {
    if (vspeed > 0) {
        top_left.y -= vspeed;
        vspeed = 0;
        jump();
    }
}
}