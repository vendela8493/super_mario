#include "qt_game_controller.hpp"
#include "first_level.hpp"

#include <QCoreApplication>

using biv::QtGameController;

QtGameController::QtGameController(Game& game, QtGameMap& game_map, QtUIFactory& factory)
    : game(game), game_map(game_map), factory(factory),
      game_level(std::make_unique<FirstLevel>(&factory)), mario(factory.get_mario()) {
    connect(this, &QtGameController::mario_died, this, &QtGameController::restart_level);
    connect(this, &QtGameController::level_completed, this, &QtGameController::advance_level);
    connect(this, &QtGameController::exit_requested, this, &QtGameController::finish_game);
	connect(&timer, &QTimer::timeout, this, &QtGameController::tick);
	connect(this, &QtGameController::map_right_requested,
            this, &QtGameController::move_map_right);
    connect(this, &QtGameController::map_left_requested,
            this, &QtGameController::move_map_left);
    connect(this, &QtGameController::jump_requested,
            this, &QtGameController::jump_mario);
    connect(this, &QtGameController::camera_step_requested,
            this, &QtGameController::update_camera);
    connect(this, &QtGameController::horizontal_step_requested,
            this, &QtGameController::step_horizontally);
    connect(this, &QtGameController::vertical_step_requested,
            this, &QtGameController::step_vertically);
    connect(this, &QtGameController::water_check_requested,
            this, &QtGameController::check_water);
}

void QtGameController::start() {
    timer.start(10);
}

void QtGameController::set_key(int key, bool pressed) {
    if (!timer.isActive()) {
        if (key == Qt::Key_Q && pressed) {
            emit exit_requested();
        }
        return;
    }

    if (pressed) {
        pressed_keys.insert(key);
    } else {
        pressed_keys.remove(key);
    }
}

void QtGameController::clear_keys() {
    pressed_keys.clear();
}

void QtGameController::finish_game() {
    timer.stop();
    game.finish();
    QCoreApplication::quit();
}

void QtGameController::apply_input() {
    if (pressed_keys.contains(Qt::Key_A)) {
        emit map_right_requested();
    } else if (pressed_keys.contains(Qt::Key_D)) {
        emit map_left_requested();
    } else if (pressed_keys.contains(Qt::Key_Space)) {
        emit jump_requested();
    } else if (pressed_keys.contains(Qt::Key_Q)) {
        emit exit_requested();
    }
}

void QtGameController::move_map_right() {
    mario->move_map_right();
    if (!game.check_static_collisions(mario)) {
        game.move_map_right();
    }
    mario->move_map_left();
}

void QtGameController::move_map_left() {
    mario->move_map_left();
    if (!game.check_static_collisions(mario)) {
        game.move_map_left();
    }
    mario->move_map_right();
}

void QtGameController::jump_mario() {
    mario->jump();
}

void QtGameController::update_camera() {
    switch (mario->get_camera_direction()) {
        case 1:
            if (!game.check_static_collisions(mario)) {
                game.move_map_right();
            }
            break;
        case -1:
            if (!game.check_static_collisions(mario)) {
                game.move_map_left();
            }
            break;
    }
}

void QtGameController::step_horizontally() {
    game.move_objs_horizontally();
    game.check_horizontally_static_collisions();
}

void QtGameController::step_vertically() {
    game.move_objs_vertically();
    game.check_mario_collision();
    game.check_vertically_static_collisions();
}

void QtGameController::check_water(int y) {
    mario->process_water_collision(y);
}

void QtGameController::tick() {
	apply_input();
    if (game.is_finished()) {
        return;
    }
	
    emit camera_step_requested();
    emit horizontal_step_requested();
    emit vertical_step_requested();
    emit water_check_requested(game_map.water_y());
	
	if (game_map.is_below_map(mario->get_top()) || !mario->is_active()) {
        emit mario_died();
        return;
    }
    if (game.is_level_end()) {
        emit level_completed();
        return;
    }
    emit frame_ready();
}

void QtGameController::restart_level() {
    timer.stop();
    clear_keys();
    game_level->restart();
    mario = factory.get_mario();
    game.start_level();
    emit frame_ready();
    QTimer::singleShot(1000, this, &QtGameController::resume_level);
}

void QtGameController::advance_level() {
    timer.stop();
    if (game_level->is_final()) {
        emit exit_requested();
        return;
    }

    clear_keys();
    GameLevel* next_level = game_level->get_next();
    game_level.reset(next_level);
    mario = factory.get_mario();
    game.start_level();
    emit frame_ready();
    QTimer::singleShot(1000, this, &QtGameController::resume_level);
}

void QtGameController::resume_level() {
    if (!game.is_finished()) {
        start();
    }
}