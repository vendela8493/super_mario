#include "qt_game_map.hpp"
#include "collisionable.hpp"
#include "rect.hpp"

#include <QPainter>

using biv::QtGameMap;

QtGameMap::QtGameMap(int height, int width)
    : GameMap(height, width), buffer(width * CELL_PX, height * CELL_PX) {
    screen.setFixedSize(buffer.size());
    screen.setWindowTitle("Super Mario");
}

int QtGameMap::water_y() const noexcept {
    return height - 3;
}

void QtGameMap::clear() noexcept {
    buffer.fill(QColor("#bdeafa"));
    QPainter painter(&buffer);
    painter.fillRect(0, water_y() * CELL_PX,
                     buffer.width(), 3 * CELL_PX, QColor("#167ca3"));
}

void QtGameMap::add_obj(std::shared_ptr<Rect> rect, const QColor& color,
                        const biv::Collisionable* active_object,
                        const QColor& inactive_color) {
    objects.push_back({rect, color, active_object, inactive_color});
}

void QtGameMap::refresh() noexcept {
    clear();
	QPainter painter(&buffer);

    for (const DrawObject& object : objects) {
        QColor color = object.color;
        if (object.active_object && !object.active_object->is_active()) {
            color = object.inactive_color;
        }
        if (!color.isValid()) {
            continue;
        }

        const Rect& rect = *object.rect;
        painter.fillRect(rect.get_left() * CELL_PX, rect.get_top() * CELL_PX,
                         (rect.get_right() - rect.get_left()) * CELL_PX,
                         (rect.get_bottom() - rect.get_top()) * CELL_PX, color);
    }
}

void QtGameMap::remove_objs() {
	objects.clear();
}

void QtGameMap::show() const noexcept {
    screen.setPixmap(buffer);
}

biv::GameScreen* QtGameMap::get_screen() noexcept {
    return &screen;
}

void QtGameMap::open_window() {
    screen.show();
	screen.setFocus();
}

void QtGameMap::draw_frame() {
    refresh();
    show();
}