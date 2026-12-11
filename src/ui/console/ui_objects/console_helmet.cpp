#include "console_helmet.hpp"

using biv::ConsoleHelmet;

ConsoleHelmet::ConsoleHelmet(const Coord& top_left, const int width, const int height) 
	: Helmet(top_left, width, height) {}

char ConsoleHelmet::get_brush() const noexcept {
	return '`';
}
