#pragma once

#include "console_ui_obj_rect_adapter.hpp"
#include "helmet.hpp"

namespace biv {
	class ConsoleHelmet : public Helmet, public ConsoleUIObjectRectAdapter {
		public:
			ConsoleHelmet(const Coord& top_left, const int width, const int height);

			char get_brush() const noexcept override;
	};
}
