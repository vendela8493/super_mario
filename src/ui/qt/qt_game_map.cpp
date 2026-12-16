#include "qt_game_map.hpp"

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

void QtGameMap::refresh() noexcept {
    clear();
}

void QtGameMap::remove_objs() {}

void QtGameMap::show() const noexcept {
    screen.setPixmap(buffer);
}

void QtGameMap::open_window() {
    screen.show();
}

void QtGameMap::draw_frame() {
    refresh();
    show();
}