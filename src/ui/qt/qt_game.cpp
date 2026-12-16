#include "qt_game.hpp"

using biv::QtGame;

QtGame::QtGame() {
    connect(this, &QtGame::horizontal_contact, this, &QtGame::hit_horizontal_obstacle);
    connect(this, &QtGame::mario_contact, this, &QtGame::interact_with_mario);
    connect(this, &QtGame::vertical_contact, this, &QtGame::hit_vertical_obstacle);
    connect(this, &QtGame::platform_contact, this, &QtGame::land_on_platform);
}

void QtGame::on_horizontal_contact(Collisionable* obj, Rect* obstacle) noexcept {
    emit horizontal_contact(obj, obstacle);
}

void QtGame::hit_horizontal_obstacle(Collisionable* obj, Rect* obstacle) {
    obj->process_horizontal_static_collision(obstacle);
}

void QtGame::on_mario_contact(Collisionable* obj, Collisionable* hero) noexcept {
    emit mario_contact(obj, hero);
}

void QtGame::interact_with_mario(Collisionable* obj, Collisionable* hero) {
    obj->process_mario_collision(hero);
}

void QtGame::on_vertical_contact(Collisionable* obj, Rect* support) noexcept {
    emit vertical_contact(obj, support);
}

void QtGame::hit_vertical_obstacle(Collisionable* obj, Rect* support) {
    obj->process_vertical_static_collision(support);
}

void QtGame::on_platform_contact(MoveCollisionable* rider, Movable* platform) noexcept {
    emit platform_contact(rider, platform);
}

void QtGame::land_on_platform(MoveCollisionable* rider, Movable* platform) {
    rider->process_move_collision(platform);
}