target_sources(${PROJECT_NAME} PRIVATE
    qt_game_controller.cpp
    qt_game_controller.hpp
	qt_game_map.cpp
    qt_game_map.hpp
	qt_ui_factory.cpp
    qt_ui_factory.hpp
	game_screen.cpp
    game_screen.hpp
	qt_game.cpp
    qt_game.hpp
)
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)