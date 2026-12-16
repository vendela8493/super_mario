#include "first_level.hpp"
#include "qt_ui_factory.hpp"

#include <QApplication>
#include <QLabel>
#include <QDebug>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
	
    biv::Game game;
    biv::QtUIFactory factory(&game);
    auto* game_map = factory.get_game_map(28, 80);
    biv::FirstLevel level(&factory);

    game_map->draw_frame();
    game_map->open_window();
	
    return app.exec();
}