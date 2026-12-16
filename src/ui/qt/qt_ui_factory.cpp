#include "qt_ui_factory.hpp"

#include "box.hpp"
#include "enemy.hpp"
#include "flyable_enemy.hpp"
#include "jumpable_enemy.hpp"
#include "full_box.hpp"
#include "money.hpp"
#include "helmet.hpp"
#include "platform.hpp"
#include "ship.hpp"

using biv::QtUIFactory;

QtUIFactory::QtUIFactory(biv::Game* game) : UIFactory(game) {}

QtUIFactory::~QtUIFactory() {
    clear_data();
}

void QtUIFactory::clear_data() {
    game->remove_objs();
    mario = nullptr;
    if (game_map) {
        game_map->remove_objs();
    }
}

biv::QtGameMap* QtUIFactory::get_game_map(int height, int width) {
    if (!game_map) {
        game_map = std::make_unique<QtGameMap>(height, width);
    }
    return game_map.get();
}

biv::Mario* QtUIFactory::get_mario() {
    return mario;
}

void QtUIFactory::create_box(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Box>(pos, width, height);
    game_map->add_obj(obj, QColor("#855c49"));
    game->add_map_movable(obj.get());
    game->add_static_obj(obj.get());
}

void QtUIFactory::create_enemy(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Enemy>(pos, width, height);
    game_map->add_obj(obj, QColor("#986342"));
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_flyable_enemy(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<FlyableEnemy>(pos, width, height);
    game_map->add_obj(obj, QColor("#8957b6"));
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_jumpable_enemy(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<JumpableEnemy>(pos, width, height);
    game_map->add_obj(obj, QColor("#447a42"));
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_full_box(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<FullBox>(pos, width, height, this);
    game_map->add_obj(obj, QColor("#e69228"), obj.get(), QColor("#907661"));
    game->add_map_movable(obj.get());
    game->add_static_obj(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_mario(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Mario>(pos, width, height);
    game_map->add_obj(obj, QColor("#d1333b"));
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
    game->add_move_collisionable_obj(obj.get());
    game->add_mario(obj.get());
    mario = obj.get();
}

void QtUIFactory::create_money(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Money>(pos, width, height);
    game_map->add_obj(obj, QColor("#ffc51a"), obj.get());
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_helmet(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Helmet>(pos, width, height);
    game_map->add_obj(obj, QColor("#f3f7ff"), obj.get());
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
}

void QtUIFactory::create_platform(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Platform>(pos, width, height);
    game_map->add_obj(obj, QColor("#325969"));
    game->add_map_movable(obj.get());
    game->add_movable(obj.get());
    game->add_collisionable(obj.get());
    game->add_movable_platform_obj(obj.get());
}

void QtUIFactory::create_ship(const Coord& pos, int width, int height) {
    auto obj = std::make_shared<Ship>(pos, width, height);
    game_map->add_obj(obj, QColor("#405167"));
    game->add_map_movable(obj.get());
    game->add_static_obj(obj.get());
}