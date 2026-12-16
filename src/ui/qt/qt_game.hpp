#pragma once

#include <QObject>

#include "game.hpp"

namespace biv {
    class QtGame : public QObject, public Game {
        Q_OBJECT

    public:
        QtGame();

    signals:
        void horizontal_contact(Collisionable* obj, Rect* obstacle);
        void mario_contact(Collisionable* obj, Collisionable* hero);
        void vertical_contact(Collisionable* obj, Rect* support);
        void platform_contact(MoveCollisionable* rider, Movable* platform);

    protected:
        void on_horizontal_contact(Collisionable* obj, Rect* obstacle) noexcept override;
        void on_mario_contact(Collisionable* obj, Collisionable* hero) noexcept override;
        void on_vertical_contact(Collisionable* obj, Rect* support) noexcept override;
        void on_platform_contact(MoveCollisionable* rider, Movable* platform) noexcept override;

    private slots:
        void hit_horizontal_obstacle(Collisionable* obj, Rect* obstacle);
        void interact_with_mario(Collisionable* obj, Collisionable* hero);
        void hit_vertical_obstacle(Collisionable* obj, Rect* support);
        void land_on_platform(MoveCollisionable* rider, Movable* platform);
    };
}