#include "first_level.hpp"
#include "qt_ui_factory.hpp"

#include <QApplication>
#include <QDebug>
#include <QLabel>
#include <QDebug>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
	
    biv::Game game;
    biv::QtUIFactory factory(&game);
    auto* game_map = factory.get_game_map(28, 80);
    biv::FirstLevel level(&factory);

	auto* screen = game_map->get_screen();
    QObject::connect(screen, &biv::GameScreen::key_changed, screen,
                     [](int key, bool pressed) {
                         qDebug() << "key" << key << pressed;
                     });
    QObject::connect(screen, &biv::GameScreen::input_cleared, screen,
                     [] { qDebug() << "clear"; });

    game_map->draw_frame();
    game_map->open_window();
	
    return app.exec();
}