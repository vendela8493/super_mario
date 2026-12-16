#include "game.hpp"

#include <algorithm>

using biv::Game;

Game::Game() {}

void Game::on_horizontal_contact(Collisionable* obj, Rect* obstacle) noexcept {
    obj->process_horizontal_static_collision(obstacle);
}

void Game::on_mario_contact(Collisionable* obj, Collisionable* hero) noexcept {
    obj->process_mario_collision(hero);
}

void Game::on_vertical_contact(Collisionable* obj, Rect* support) noexcept {
    obj->process_vertical_static_collision(support);
}

void Game::on_platform_contact(MoveCollisionable* rider, Movable* platform) noexcept {
    rider->process_move_collision(platform);
}

void Game::add_collisionable(Collisionable* obj) {
	collisionable_objs.push_back(obj);
}

void Game::add_map_movable(MapMovable* obj) {
	map_movable_objs.push_back(obj);
}

void Game::add_mario(Mario* obj) {
	mario = obj;
}

void Game::add_movable(Movable* obj) {
	movable_objs.push_back(obj);
}

void Game::add_static_obj(Rect* obj) {
	static_objs.push_back(obj);
}

void Game::add_move_collisionable_obj(MoveCollisionable* obj) {
    move_collisionable_objs.push_back(obj);
}

void Game::add_movable_platform_obj(Movable* obj) {
    movable_platform_objs.push_back(obj);
}

void Game::check_horizontally_static_collisions() noexcept {
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				on_horizontal_contact(obj, static_obj);
				break;
			}
		}
	}
}

void Game::check_mario_collision() {
	for (int i = 0; i < collisionable_objs.size(); i++) {
		Collisionable* obj = collisionable_objs[i];
		if (obj->has_collision(mario)) {
			on_mario_contact(obj, mario);
			if (!mario->is_active()) {
				break;
			} else if (!obj->is_active()) {
				collisionable_objs[i] = collisionable_objs.back();
				collisionable_objs.pop_back();
				i--;
			}
		}
	}
}

bool Game::check_static_collisions(Collisionable* obj) const noexcept {
	for (Rect* static_obj: static_objs) {
		if (obj->has_collision(static_obj)) {
			return true;
		}
	}
	return false;
}

void Game::check_vertically_static_collisions() noexcept {
	if (mario->has_collision(static_objs[static_objs.size() - 1])) {
		is_level_end_ = true;
	}
	
	for (Collisionable* obj: collisionable_objs) {
		for (Rect* static_obj: static_objs) {
			if (obj->has_collision(static_obj)) {
				on_vertical_contact(obj, static_obj);
				break;
			}
		}
	}
	
	for (MoveCollisionable* obj: move_collisionable_objs) {
        for (Movable* movable_platform_obj: movable_platform_objs) {
            if (obj->has_collision(movable_platform_obj)) {
                on_platform_contact(obj, movable_platform_obj);
                break;
            }
        }
    }
}

void Game::finish() noexcept {
	is_finished_ = true;
}

bool Game::is_finished() const noexcept {
	return is_finished_;
}

bool Game::is_level_end() const noexcept {
	return is_level_end_;
}

void Game::move_map_left() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_left();
	}
}

void Game::move_map_right() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_right();
	}
}

void Game::move_objs_horizontally() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_horizontally();
	}
}

void Game::move_objs_vertically() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_vertically();
	}
}

void Game::remove_collisionable(Collisionable* obj) {
	remove_obj(collisionable_objs, obj);
}

void Game::remove_map_movable(MapMovable* obj) {
	remove_obj(map_movable_objs, obj);
}

void Game::remove_mario() noexcept {
	mario = nullptr;
}

void Game::remove_movable(Movable* obj) {
	remove_obj(movable_objs, obj);
}

void Game::remove_move_collisionable_obj(MoveCollisionable* obj) {
    remove_obj(move_collisionable_objs, obj);
}

void Game::remove_movable_platform_obj(Movable* obj) {
    remove_obj(movable_platform_objs, obj);
}

void Game::remove_objs() {
	collisionable_objs.clear();
	map_movable_objs.clear();
	movable_objs.clear();
	move_collisionable_objs.clear();
    movable_platform_objs.clear();
	static_objs.clear();
	remove_mario();
}

void Game::remove_static_obj(Rect* obj) {
	remove_obj(static_objs, obj);
}

void Game::start_level() noexcept {
	is_level_end_ = false;
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
template<class T>
void Game::remove_obj(std::vector<T*>& container, T* obj) {
	container.erase(
		std::remove(
			container.begin(), container.end(), obj
		), 
		container.end()
	);
}
