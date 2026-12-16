#include "qt_game_controller.hpp"

#include <QApplication>
#include <QLabel>
#include <QDebug>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QLabel screen("Super Mario");
    screen.setFixedSize(80 * 12, 28 * 12);
    screen.show();
	biv::QtGameController controller;
	QObject::connect(&controller, &biv::QtGameController::frame_ready,
					 &screen, [] { qDebug() << "frame"; });
    return app.exec();
}