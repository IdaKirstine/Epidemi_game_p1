//
// Created by Frede on 27-11-2026.
//
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "End_Screen.h"
#include "Obstacle.h"
#include "Goal.h"
#include "Player.h"
#include "Game_board.h"
#include <ctype.h>
#include <windows.h>

//function prototype
int run_game(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacle[], Goal goal_position);

int main (void) {
    srand(time(NULL)); //makes sure that random is random
    SetConsoleOutputCP(CP_UTF8); // for unicode transformation (display of hearts)

    //initialization of game elements
    Player current_player = create_player(); //define player element

    //define obstacles
    Obstacle obstacle[number_of_obstacles];
    create_obstacle(obstacle);

    //define goal and game board
    Goal goal_position = goal_coordinates();
    char game_board[y_arena][x_arena];
    initialize_game_board(game_board);


    //print introduction
    introduction();
    game_instructions();

    //ask if want to wash hands
    wash_hands ();

    //play a round of the game, and save the end status
    int game = run_game(game_board, current_player, obstacle, goal_position);

    // big loop with restart
    //basically the loop condition is that if the player wants to restart

    while (EndScreen(game) == 1) { // if the player wants to restart

        //reset game elements and variables
        current_player = create_player(); //define player element
        INFECTED_COUNT= 0;
        create_obstacle(obstacle);
        goal_position = goal_coordinates();
        initialize_game_board(game_board);

        //ask if want to wash hands
        wash_hands();
        game = run_game(game_board, current_player, obstacle, goal_position);
    }

    return 0;
}

//main game loop of the game
int run_game(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacle[], Goal goal_position) {
    while (1) {

        //checks for pressed key, and what key is pressed, and translates it into a player movement
        if (kbhit()) { //checks for key hit
            move_player(&current_player, getch()); // gets the exact key
        }

        //checks if the obstacle is within player's trans_circle, and changes infection status (and counts them)
        infection_status(current_player, obstacle);

        //checks if obstacle is within obstacle's trans circle and changes infection status and counts
        infection_status_obstacle(obstacle);

        //updates the infection over time, to create a non blocking animation.
        update_infection_time(obstacle);

        //generate a game board
        generate_game_board(game_board, current_player, obstacle, goal_position);

        //not needed when infection_status also counts infected enemies.
        //INFECTED_COUNT = count_infected(enemies);

        // Calculate remaining lives
        int lives = count_lives(INFECTED_COUNT);

        //check if reached goal. if yes return 1 =  print end screen (WIN)
        if (reached_goal(current_player, goal_position) == 1) {
            //EndScreen(1); // does not need to be here because the correct endscreen will be shown in the while loop above
            return 1;
            break;//break loop
        }

        // if all lives are lost, show endscreen 2 (lose scenario)
        if (lives == 0) {
            //EndScreen(2);
            return 2;
            break; //break loop
        }

        // print remaining lives
        display_lives(lives);

        //print game board incl. Player position, obstacles, goal, and transmission circle
        print_game_board(game_board, current_player, obstacle);

        Sleep(800); // The loop waits x ms before looping again. Part of windows.h library
    }
    return 0;
}









   
   







   


    





