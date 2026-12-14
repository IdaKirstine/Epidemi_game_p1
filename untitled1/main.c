//
// Created by Frede on 27-11-2026.
//
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "EndScreen.h"
#include "enemies.h"
#include "goal.h"
#include "Player.h"
#include "arena.h"
#include <ctype.h>
#include <windows.h>
//function prototype
int run_game(char arena[y_arena][x_arena], Player current_player, Enemy enemies[], Goal goal_position);

int main (void) {
    
    srand(time(NULL)); //makes sure that random truely is random
    SetConsoleOutputCP(CP_UTF8); // for unicode transformation

    //initialization of game elements
    Player current_player = create_player(); //define player element
    Enemy enemies[number_of_enemies];

    create_enemy(enemies);
    Goal goal_position = goal_coordinates();
    char arena[y_arena][x_arena];
    initialize_arena(arena);

    //print introduction
    introduction();
    game_instructions();

    //ask if want to wash hands
    wash_hands ();

    int game = run_game(arena, current_player, enemies, goal_position);

    // big loop with restart
    //basically the loop condition is that if the player wants to restart

    while (EndScreen(game) == 1) {
        current_player = create_player(); //define player element
        INFECTED_COUNT= 0;
        create_enemy(enemies);
        goal_position = goal_coordinates();
        initialize_arena(arena);

        wash_hands();
        game = run_game(arena, current_player, enemies, goal_position);
    }

    return 0;
}

//main game loop of the game
int run_game(char arena[y_arena][x_arena], Player current_player, Enemy enemies[], Goal goal_position) {
    while (1) {

        //checks for pressed key, and what key is pressed, and translates it into a player movement
        if (kbhit()) { //checks for key hit
            move_player(&current_player, getch()); // gets the exact key
        }

         // Update infection time
        update_infection_time(enemies);
        
        //checks if the enemy is whithin trans_circle, and changes infection status (and counts them)
        infection_status(current_player, enemies);
        infection_status_enemy(enemies);

        //generate random arena
        generate_arena(arena, current_player, enemies, goal_position);

        //not needed when infection_status also counts infected enemies.
        //INFECTED_COUNT = count_infected(enemies);


        // Calculate remaining lives
        int lives = count_lives(INFECTED_COUNT);

        //check if reached goal. if yes then print end screen (WIN)
        if (reached_goal(current_player, goal_position) == 1) {
            //EndScreen(1); // does not need to be here because the correct endscreen will be shown in the while loop above
            return 1;
            break;
        }

        // if all lives are lost, show endscreen 2 (lose scenario)
        if (lives == 0) {
            //EndScreen(2);
            return 2;
            break; //break loop
        }

        // print remaining lives
        display_lives(lives);

        //print arena incl. Player position, enemies, goal, and transmission circle
        print_arena(arena, current_player, enemies);

        Sleep(800); // The loop waits x ms before looping again. Part of windows.h library
    }
    return 0;
}









   
   







   


    





