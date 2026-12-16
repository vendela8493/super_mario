#include "first_level.hpp"
#include "qt_ui_factory.hpp"
#include "qt_game_controller.hpp"
#include "qt_game.hpp"

#include <QApplication>
#include <QLabel>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
	
    biv::QtGame game;
    biv::QtUIFactory factory(&game);
    auto* game_map = factory.get_game_map(28, 80);
    biv::FirstLevel level(&factory);

	auto* screen = game_map->get_screen();
	biv::QtGameController controller(game, *game_map, factory.get_mario());
    QObject::connect(screen, &biv::GameScreen::key_changed,
                     &controller, &biv::QtGameController::set_key);
    QObject::connect(screen, &biv::GameScreen::input_cleared,
                     &controller, &biv::QtGameController::clear_keys);
    QObject::connect(screen, &biv::GameScreen::quit_requested,
                     &controller, &biv::QtGameController::finish_game);
    QObject::connect(&controller, &biv::QtGameController::frame_ready,
                     screen, [game_map] { game_map->draw_frame(); });

    game_map->draw_frame();
    game_map->open_window();
	controller.start();
	
    return app.exec();
}