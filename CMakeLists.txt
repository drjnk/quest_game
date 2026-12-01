cmake_minimum_required(VERSION 3.10)
project(quest_game C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Curses REQUIRED)

#include_directories(${CMAKE_SOURCE_DIR}/include)
#include_directories(${CURSES_INCLUDE_DIRS})

add_executable(quest_game
	src/main.c
	src/screenman.c
	src/location.c
	src/player.c
	src/sprite.c
	src/entity.c
	src/dialogue.c
)

target_link_libraries(quest_game PRIVATE ${CURSES_LIBRARIES})
