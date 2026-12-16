#pragma once

#include <QLabel>
#include <QPixmap>

#include "game_map.hpp"

namespace biv {
    class QtGameMap : public GameMap {
        mutable QLabel screen;
        QPixmap buffer;

    public:
        static constexpr int CELL_PX = 12;

        QtGameMap(int height, int width);
        int water_y() const noexcept;

        void clear() noexcept override;
        void refresh() noexcept override;
        void remove_objs() override;
        void show() const noexcept override;
        void open_window();
        void draw_frame();
    };
}