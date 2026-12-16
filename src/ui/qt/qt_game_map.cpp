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
	painter.drawTiledPixmap(buffer.rect(), sky_sprite);
	
    const int surface = water_y() * CELL_PX;
	const QRect water(0, surface, buffer.width(), 3 * CELL_PX);
	painter.fillRect(water, QColor("#167ca3"));
	painter.drawTiledPixmap(water, water_sprite);
    painter.fillRect(0, surface, buffer.width(), 3, QColor("#a6e7ef"));
}

void QtGameMap::add_obj(std::shared_ptr<Rect> rect, const QColor& color,
						const QString& sprite_path,
                        const biv::Collisionable* active_object,
                        const QColor& inactive_color,
						const QString& inactive_sprite_path,
                        bool tiled) {
    objects.push_back({rect, color, active_object, inactive_color,
					   QPixmap(sprite_path), QPixmap(inactive_sprite_path), tiled});
}

void QtGameMap::refresh() noexcept {
    clear();
	QPainter painter(&buffer);

    for (const DrawObject& object : objects) {
        const bool inactive = object.active_object && !object.active_object->is_active();
        const QColor& color = inactive ? object.inactive_color : object.color;
        const QPixmap& sprite = inactive ? object.inactive_sprite : object.sprite;
        if (!color.isValid()) {
            continue;
        }

        const Rect& rect = *object.rect;
        const QRect area(rect.get_left() * CELL_PX, rect.get_top() * CELL_PX,
                         (rect.get_right() - rect.get_left()) * CELL_PX,
                         (rect.get_bottom() - rect.get_top()) * CELL_PX);
        if (sprite.isNull()) {
            painter.fillRect(area, color);
        } else if (object.tiled) {
            painter.drawTiledPixmap(area, sprite);
        } else {
            const QSize size = sprite.size().scaled(area.size(), Qt::KeepAspectRatio);
            const QRect sprite_area(area.left() + (area.width() - size.width()) / 2,
                                    area.top() + area.height() - size.height(),
                                    size.width(), size.height());
            painter.drawPixmap(sprite_area, sprite);
        }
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