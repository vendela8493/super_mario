#pragma once

#include <QLabel>

namespace biv {
    class GameScreen : public QLabel {
        Q_OBJECT

    public:
        GameScreen();

    signals:
        void key_changed(int key, bool pressed);
        void input_cleared();
        void quit_requested();

    protected:
        void keyPressEvent(QKeyEvent* event) override;
        void keyReleaseEvent(QKeyEvent* event) override;
        void focusOutEvent(QFocusEvent* event) override;
        void closeEvent(QCloseEvent* event) override;
    };
}