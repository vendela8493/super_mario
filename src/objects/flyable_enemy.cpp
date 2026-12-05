#include "flyable_enemy.hpp"

namespace biv {

FlyableEnemy::FlyableEnemy(const Coord& top_left, const int width, const int height)
    : RectMapMovableAdapter(top_left, width, height) {
    vspeed = 0;
    hspeed = 0.2;
}

Rect FlyableEnemy::get_rect() const noexcept {
    return {top_left, width, height};
}

Speed FlyableEnemy::get_speed() const noexcept {
    return {vspeed, hspeed};
}

void FlyableEnemy::move_vertically() noexcept {
}

void FlyableEnemy::process_horizontal_static_collision(Rect* obj) noexcept {
    hspeed = -hspeed;
    move_horizontally();
}

void FlyableEnemy::process_mario_collision(Collisionable* mario) noexcept {
    if (mario->get_speed().v > 0 && mario->get_speed().v != V_ACCELERATION) {
        kill();
    } else {
        mario->kill();
    }
}

void FlyableEnemy::process_vertical_static_collision(Rect* obj) noexcept {

    top_left.x += hspeed;
    if (!has_collision(obj)) {
        process_horizontal_static_collision(obj);
    } else {
        top_left.x -= hspeed;
    }
}
}