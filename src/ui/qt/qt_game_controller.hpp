#pragma once

#include <QObject>
#include <QSet>
#include <QTimer>

#include "game.hpp"
#include "qt_game_map.hpp"

namespace biv {
    class QtGameController : public QObject {
        Q_OBJECT
		
		Game& game;
        QtGameMap& game_map;
        Mario* mario;
        QTimer timer;
        QSet<int> pressed_keys;

        void apply_input();

    public:
        QtGameController(Game& game, QtGameMap& game_map, Mario* mario);
        void start();

    public slots:
        void tick();
		void set_key(int key, bool pressed);
        void clear_keys();
        void finish_game();
		void move_map_right();
        void move_map_left();
        void jump_mario();
        void update_camera();
        void step_horizontally();
        void step_vertically();
        void check_water(int y);

    signals:
        void frame_ready();
		void map_right_requested();
        void map_left_requested();
        void jump_requested();
        void camera_step_requested();
        void horizontal_step_requested();
        void vertical_step_requested();
        void water_check_requested(int y);
    };
}