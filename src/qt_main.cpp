#include <QApplication>
#include <QLabel>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QLabel screen("Super Mario");
    screen.setFixedSize(80 * 12, 28 * 12);
    screen.show();
    return app.exec();
}