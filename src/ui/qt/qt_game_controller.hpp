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
        void update_camera();

    public:
        QtGameController(Game& game, QtGameMap& game_map, Mario* mario);
        void start();

    public slots:
        void tick();
		void set_key(int key, bool pressed);
        void clear_keys();
        void finish_game();

    signals:
        void frame_ready();
    };
}