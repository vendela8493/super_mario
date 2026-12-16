#pragma once

#include "game_screen.hpp"
#include "game_map.hpp"

#include <memory>
#include <vector>

#include <QColor>
#include <QPixmap>

namespace biv {
	class Collisionable;
    class Rect;
	
    class QtGameMap : public GameMap {
		struct DrawObject {
            std::shared_ptr<Rect> rect;
            QColor color;
            const Collisionable* active_object;
            QColor inactive_color;
        };
		
		std::vector<DrawObject> objects;
		
        mutable GameScreen screen;
        QPixmap buffer;

    public:
        static constexpr int CELL_PX = 12;

        QtGameMap(int height, int width);
        int water_y() const noexcept;
		void add_obj(std::shared_ptr<Rect> rect, const QColor& color,
                     const Collisionable* active_object = nullptr,
                     const QColor& inactive_color = QColor());

        void clear() noexcept override;
        void refresh() noexcept override;
        void remove_objs() override;
        void show() const noexcept override;
        GameScreen* get_screen() noexcept;
        void open_window();
        void draw_frame();
    };
}