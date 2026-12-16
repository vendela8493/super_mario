#include "game_screen.hpp"

#include <QCloseEvent>
#include <QFocusEvent>
#include <QKeyEvent>

using biv::GameScreen;

GameScreen::GameScreen() {
    setFocusPolicy(Qt::StrongFocus);
}

void GameScreen::keyPressEvent(QKeyEvent* event) {
    if (!event->isAutoRepeat()) {
        emit key_changed(event->key(), true);
    }
}

void GameScreen::keyReleaseEvent(QKeyEvent* event) {
    if (!event->isAutoRepeat()) {
        emit key_changed(event->key(), false);
    }
}

void GameScreen::focusOutEvent(QFocusEvent* event) {
    emit input_cleared();
    QLabel::focusOutEvent(event);
}

void GameScreen::closeEvent(QCloseEvent* event) {
    emit quit_requested();
    event->accept();
}