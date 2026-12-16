cmake_minimum_required(VERSION 3.2...3.27.5)

project(super_mario)

SET(CMAKE_CXX_FLAGS "-finput-charset=utf-8 -fexec-charset=utf-8")

if(GAME_TYPE STREQUAL "Qt")
    set(SOURCES qt_main.cpp)
else()
    set(SOURCES main.cpp)
endif()

add_executable(${PROJECT_NAME} ${SOURCES})

add_subdirectory(os_controls)
add_subdirectory(controller)
add_subdirectory(levels)
add_subdirectory(model)
add_subdirectory(objects)
add_subdirectory(ui)
add_subdirectory(util)

if(GAME_TYPE STREQUAL "WindowsConsole")
	target_compile_definitions(${PROJECT_NAME} PRIVATE WINDOWS_CONSOLE)
elseif(GAME_TYPE STREQUAL "LinuxConsole")
	target_link_libraries(${PROJECT_NAME} ncurses pthread)
	target_compile_definitions(${PROJECT_NAME} PRIVATE LINUX_CONSOLE)
elseif(GAME_TYPE STREQUAL "Qt")
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
	set(sprite_dir "${CMAKE_CURRENT_SOURCE_DIR}/ui/qt/sprites")
	qt_add_resources(${PROJECT_NAME} "mario_art"
        PREFIX "/art"
        BASE "${sprite_dir}"
        FILES
            "${sprite_dir}/mario.png"
            "${sprite_dir}/box.png"
            "${sprite_dir}/enemy.png"
            "${sprite_dir}/flyable_enemy.png"
            "${sprite_dir}/jumpable_enemy.png"
            "${sprite_dir}/full_box.png"
            "${sprite_dir}/empty_box.png"
            "${sprite_dir}/money.png"
            "${sprite_dir}/helmet.png"
            "${sprite_dir}/platform.png"
            "${sprite_dir}/ship.png"
            "${sprite_dir}/sky.png"
            "${sprite_dir}/water.png"
    )
    set_target_properties(${PROJECT_NAME} PROPERTIES AUTOMOC ON)
    target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)
    target_compile_definitions(${PROJECT_NAME} PRIVATE QT_UI)
endif()
