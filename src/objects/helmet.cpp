#include "helmet.hpp"

#include "mario.hpp"

using biv::Helmet;

Helmet::Helmet(const Coord& top_left, const int width, const int height) 
	: RectMapMovableAdapter(top_left, width, height) {
	vspeed = 0;
	hspeed = 0.2;
}

biv::Rect Helmet::get_rect() const noexcept {
	return {top_left, width, height};
}

biv::Speed Helmet::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Helmet::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void Helmet::process_mario_collision(Collisionable* mario) noexcept {
	mario->water_walking();
	kill();
}

void Helmet::process_vertical_static_collision(Rect* obj) noexcept {
	if (vspeed > 0) {
		top_left.y -= vspeed;
		vspeed = 0;
	}
}
