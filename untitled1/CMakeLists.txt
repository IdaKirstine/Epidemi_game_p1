cmake_minimum_required(VERSION 3.14)

project(untitled1)
set(CMAKE_C_STANDARD 11)

add_executable(main main.c)
        

add_library(arena arena.c)
add_library(Player_movement Player_movement.c)
add_library(Player_creation Player_creation.c)
add_library(Endscreen Endscreen.c)
add_library(goal goal.c)
add_library(enemies enemies.c)

target_link_libraries(main PRIVATE

        arena
        Player_movement
        Player_creation
        Endscreen
        goal
        enemies

)

