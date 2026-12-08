//
// Created by Frede on 27-11-2026.
//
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


int main (void) {


    Player current_player = create_player(); //define player element
    int infected_count = 0; //tæller -> smides ind sammen med liv funktion
    char movement_input; //user input
    Enemies enemies[5];
    create_enemies(enemies);
    srand(time(NULL)); //sørger for random er random

        // big loop with restart
    //basically the loop condition is that if the player wants to restart
    // some end screen function returning int and returning false (0)
    //the loop should run
    while (EndScreen() != 1) {
        //print introduction
        introduction();
        game_instructions();
        
        //ask if want to wash hands
         wash_hands ();
        
        // generate board
        char arena[x_arena][y_arena];
        initialize_arena(arena);
        print_arena(); 
       
        //testing game loop the one with movement
        // this could be made an individual function. What do we think? 
        // it would be smart, and keep main more clean
        while (infected_count < 3) //skal være individuel funktion
        {
            //check for user key movement
            scanf("%c", &movement_input); //input is scanned and is saved in input, space eliminates possible whitespace
            move_player(&current_player, movement_input);//move_player funktion,input and current player send with

            //check for obstacles within circle
            // here we check how many enemies we infected if they are within our transmission circle
            infection_status(current_player, enemies);
            
             //infect them
            //
             //check if reached goal
            int won = reached_goal(current_player, goal);
             //if yes then cut to endscreen
             //update the player's position (draw them in their new position)
             //In that order more or less
            
           

            

            // here we changing the color of ones we infected
            infected_count = count_infected(enemies);

            //and here we compare player position, finish position and the number of infected
            int outcome = the_result(infected_count, current_player);
            printf(" %d, %d\n", movement_input);


            //ændres til splittede version
            if (outcome == 1||outcome == 2) {
                choice = EndScreen(outcome);
                break;
            }

            Sleep(300); // The loop waits 300 ms before looping again. Part of windows.h library

        }
    }
        return 0;

}










   
   







   


    





