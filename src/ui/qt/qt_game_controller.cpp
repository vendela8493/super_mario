#include "qt_game_controller.hpp"

using biv::QtGameController;

QtGameController::QtGameController() {
    connect(&timer, &QTimer::timeout, this, &QtGameController::tick);
    timer.start(10);
}

void QtGameController::tick() {
    emit frame_ready();
}