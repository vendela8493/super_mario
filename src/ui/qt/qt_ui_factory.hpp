#pragma once

#include <memory>

#include "qt_game_map.hpp"
#include "ui_factory.hpp"

namespace biv {
    class QtUIFactory : public UIFactory {
        std::unique_ptr<QtGameMap> game_map;
        Mario* mario = nullptr;

    public:
        explicit QtUIFactory(Game* game);
        ~QtUIFactory();

        void clear_data() override;
        void create_box(const Coord&, int, int) override;
        void create_enemy(const Coord&, int, int) override;
        void create_flyable_enemy(const Coord&, int, int) override;
        void create_jumpable_enemy(const Coord&, int, int) override;
        void create_full_box(const Coord&, int, int) override;
        void create_mario(const Coord&, int, int) override;
        void create_money(const Coord&, int, int) override;
        void create_helmet(const Coord&, int, int) override;
        void create_platform(const Coord&, int, int) override;
        void create_ship(const Coord&, int, int) override;
        QtGameMap* get_game_map(int height, int width) override;
        Mario* get_mario() override;
    };
}