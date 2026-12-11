#pragma once

#include "move_collisionable.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace biv {
	class Mario : public MoveCollisionable {
		private:
			bool can_water_walking = false;
			
		public:
			Mario(const Coord& top_left, const int width, const int height);

			Rect get_rect() const noexcept override;
			Speed get_speed() const noexcept override;
			
			int get_camera_direction() noexcept;

			void move_map_left() noexcept;
			void move_map_right() noexcept;
			
			void move_vertically() noexcept override;

			void process_horizontal_static_collision(Rect*) noexcept override;
			void process_mario_collision(Collisionable*) noexcept override;
			void process_move_collision(Movable*) noexcept override;
			void process_vertical_static_collision(Rect*) noexcept override;
			
			void water_walking() noexcept override;
			void process_water_collision(const int water_y) noexcept;
	};
}
