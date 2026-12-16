#include "qt_game_map.hpp"

#include <QApplication>
#include <QLabel>
#include <QDebug>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    biv::QtGameMap game_map(28, 80);
    game_map.draw_frame();
    game_map.open_window();
    return app.exec();
}