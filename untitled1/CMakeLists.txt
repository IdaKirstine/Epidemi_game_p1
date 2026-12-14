cmake_minimum_required(VERSION 3.14)

project(untitled1)
set(CMAKE_C_STANDARD 11)

add_executable(main main.c)
        

add_library(game_board Game_board.c)
add_library(player_movement Player_movement.c)
add_library(player_creation Player_creation.c)
add_library(end_screen End_Screen.c)
add_library(goal goal.c)
add_library(obstacle Obstacle.c)

target_link_libraries(main PRIVATE

        game_board
        player_movement
        player_creation
        end_screen
        goal
        obstacle

)

