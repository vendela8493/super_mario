#include "console_ui_factory.hpp"

using biv::ConsoleUIFactory;

ConsoleUIFactory::ConsoleUIFactory(Game* game) : UIFactory(game) {}

void ConsoleUIFactory::clear_data() {
	game->remove_objs();
	game_map->remove_objs();
	delete mario;
	mario = nullptr;
	boxes.clear();
	full_boxes.clear();
	ships.clear();
	enemies.clear();
	moneys.clear();
	helmets.clear();
}

void ConsoleUIFactory::create_box(
	const Coord& top_left, const int width, const int height
) {
	ConsoleBox* box = new ConsoleBox(top_left, width, height);
	boxes.push_back(box);
	game->add_map_movable(box);
	game->add_static_obj(box);
	game_map->add_obj(box);
}

void ConsoleUIFactory::create_enemy(
	const Coord& top_left, const int width, const int height
) {
	ConsoleEnemy* enemy = new ConsoleEnemy(top_left, width, height);
	enemies.push_back(enemy);
	game->add_map_movable(enemy);
	game->add_movable(enemy);
	game->add_collisionable(enemy);
	game_map->add_obj(enemy);
}

void ConsoleUIFactory::create_flyable_enemy(
    const Coord& top_left, const int width, const int height
) {
    ConsoleFlyableEnemy* flyable_enemy = new ConsoleFlyableEnemy(top_left, width, height);
    flyable_enemies.push_back(flyable_enemy);
    game->add_map_movable(flyable_enemy);
    game->add_movable(flyable_enemy);
    game->add_collisionable(flyable_enemy);
    game_map->add_obj(flyable_enemy);
}

void ConsoleUIFactory::create_jumpable_enemy(
    const Coord& top_left, const int width, const int height
) {
    ConsoleJumpableEnemy* jumpable_enemy = new ConsoleJumpableEnemy(top_left, width, height);
    jumpable_enemies.push_back(jumpable_enemy);
    game->add_map_movable(jumpable_enemy);
    game->add_movable(jumpable_enemy);
    game->add_collisionable(jumpable_enemy);
    game_map->add_obj(jumpable_enemy);
}

void ConsoleUIFactory::create_full_box(
	const Coord& top_left, const int width, const int height
) {
	ConsoleFullBox* full_box = new ConsoleFullBox(top_left, width, height, this);
	full_boxes.push_back(full_box);
	game->add_collisionable(full_box);
	game->add_map_movable(full_box);
	game->add_static_obj(full_box);
	game_map->add_obj(full_box);
}

void ConsoleUIFactory::create_mario(
	const Coord& top_left, const int width, const int height
) {
	game->remove_collisionable(mario);
	game->remove_movable(mario);
	game->remove_move_collisionable_obj(mario);
	game->remove_mario();
	game_map->remove_obj(mario);
	delete mario;
	mario = nullptr;
	
	mario = new ConsoleMario(top_left, width, height);
	game->add_collisionable(mario);
	game->add_movable(mario);
	game->add_move_collisionable_obj(mario);
	game->add_mario(mario);
	game_map->add_obj(mario);
}

void ConsoleUIFactory::create_money(
	const Coord& top_left, const int width, const int height
) {
	ConsoleMoney* money = new ConsoleMoney(top_left, width, height);
	moneys.push_back(money);
	game->add_map_movable(money);
	game->add_movable(money);
	game->add_collisionable(money);
	game_map->add_obj(money);
}

void ConsoleUIFactory::create_helmet(
	const Coord& top_left, const int width, const int height
) {
	ConsoleHelmet* helmet = new ConsoleHelmet(top_left, width, height);
	helmets.push_back(helmet);
	game->add_map_movable(helmet);
	game->add_movable(helmet);
	game->add_collisionable(helmet);
	game_map->add_obj(helmet);
}

void ConsoleUIFactory::create_platform(
    const Coord& top_left, const int width, const int height
) {
    ConsolePlatform* platform = new ConsolePlatform(top_left, width, height);
    platforms.push_back(platform);
    game->add_map_movable(platform);
    game->add_movable(platform);
    game->add_collisionable(platform);
	game->add_movable_platform_obj(platform);
    game_map->add_obj(platform);
}

void ConsoleUIFactory::create_ship(
	const Coord& top_left, const int width, const int height
) {
	ConsoleShip* ship = new ConsoleShip(top_left, width, height);
	ships.push_back(ship);
	game->add_map_movable(ship);
	game->add_static_obj(ship);
	game_map->add_obj(ship);
}

biv::GameMap* ConsoleUIFactory::get_game_map(const int height, const int width) {
	if (game_map == nullptr) {
		game_map = new ConsoleGameMap(height, width);
	}
	return game_map;
}

biv::Mario* ConsoleUIFactory::get_mario() {
	return mario;
}
