/**
	- Как объекты раскладываются по контейнерам?
*/

#pragma once

#include <vector>

#include "collisionable.hpp"
#include "map_movable.hpp"
#include "mario.hpp"
#include "movable.hpp"
#include "move_collisionable.hpp"
#include "rect.hpp"

namespace biv {
	class Game {
		protected:
            virtual void on_horizontal_contact(Collisionable* obj, Rect* obstacle) noexcept;
            virtual void on_mario_contact(Collisionable* obj, Collisionable* hero) noexcept;
            virtual void on_vertical_contact(Collisionable* obj, Rect* support) noexcept;
            virtual void on_platform_contact(MoveCollisionable* rider, Movable* platform) noexcept;
			
		private:
			std::vector<MapMovable*> map_movable_objs;
			std::vector<Rect*> static_objs;
			std::vector<Collisionable*> collisionable_objs;
			std::vector<Movable*> movable_objs;
			std::vector<MoveCollisionable*> move_collisionable_objs;
            std::vector<Movable*> movable_platform_objs;
			
			Mario* mario = nullptr;
			
			bool is_finished_ = false;
			bool is_level_end_ = false;
			
		public:
			Game();
			
			void add_collisionable(Collisionable*);
			void add_map_movable(MapMovable*);
			void add_mario(Mario*);
			void add_movable(Movable*);
			void add_move_collisionable_obj(MoveCollisionable*);
            void add_movable_platform_obj(Movable*);
			void add_static_obj(Rect*);
			
			void check_horizontally_static_collisions() noexcept;
			void check_mario_collision();
			bool check_static_collisions(Collisionable* obj) const noexcept;
			void check_vertically_static_collisions() noexcept;
			
			void finish() noexcept;
			
			bool is_finished() const noexcept;
			bool is_level_end() const noexcept;
			
			void move_map_left() noexcept;
			void move_map_right() noexcept;
			void move_objs_horizontally() noexcept;
			void move_objs_vertically() noexcept;
			
			void remove_collisionable(Collisionable*);
			void remove_map_movable(MapMovable*);
			void remove_mario() noexcept;
			void remove_movable(Movable*);
			void remove_move_collisionable_obj(MoveCollisionable*);
            void remove_movable_platform_obj(Movable*);
			void remove_objs();
			void remove_static_obj(Rect*);
			
			void start_level() noexcept;

		private:
			template<class T>
			void remove_obj(std::vector<T*>& container, T* obj);
	};
}
