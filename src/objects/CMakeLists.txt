target_sources(${PROJECT_NAME}
	PRIVATE
		full_box.cpp
		flyable_enemy.cpp
		jumpable_enemy.cpp
		enemy.cpp
		mario.cpp
		money.cpp
		helmet.cpp
		platform.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
)
