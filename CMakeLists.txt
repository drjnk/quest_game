cmake_minimum_required(VERSION 3.10)
project(quest_game C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CURSES_NEED_WIDE TRUE)
set(CURSES_NEED_NCURSES TRUE)

find_package(Curses REQUIRED)

#include_directories(${CMAKE_SOURCE_DIR}/include)
#include_directories(${CURSES_INCLUDE_DIRS})

add_executable(quest_game
	src/main.c
	src/sprite.c
	src/screenman.c
	src/utils.c
	src/player.c
	src/location.c
	src/entity.c
	src/game.c
	src/dialog.c
)

target_include_directories(quest_game PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(quest_game PRIVATE
    m
    ${CURSES_LIBRARIES}
)
