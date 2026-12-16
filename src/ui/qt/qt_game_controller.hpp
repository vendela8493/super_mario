#pragma once

#include <QObject>
#include <QTimer>

namespace biv {
    class QtGameController : public QObject {
        Q_OBJECT
        QTimer timer;

    public:
        QtGameController();

    public slots:
        void tick();

    signals:
        void frame_ready();
    };
}