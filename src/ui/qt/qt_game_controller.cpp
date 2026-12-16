#include "qt_game_controller.hpp"

#include <QCoreApplication>

using biv::QtGameController;

QtGameController::QtGameController(Game& game, QtGameMap& game_map, Mario* mario)
    : game(game), game_map(game_map), mario(mario) {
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
            finish_game();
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
        finish_game();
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
	
    emit frame_ready();
	if (game_map.is_below_map(mario->get_top()) || !mario->is_active()
        || game.is_level_end()) {
        timer.stop();
    }
}