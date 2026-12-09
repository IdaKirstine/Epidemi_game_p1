//
// Created by Frede on 27-11-2026.
//
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include "enemies.h"
#include "colors.h"
#include "Player.h"
#include <windows.h>
#include "arena.h"
//enemy creation(the array of enemies?)
//enemies place on the arena
void create_enemy(Enemy enemies[]) {
    // i am doing the for loop for making random numbers for enemies position
    // i also gonna use srand for getting different numbers every time(in main)
    for (int i = 0; i < number_of_enemies; i++) {
        //different max and min values depending on if row or column.
        //makes sure the enemeies doesnt spawn outside of the arena
        int min_row = 1;
        int max_row = y_arena - 2;
        int min_col = 1;
        int max_col = x_arena - 2;

        enemies[i].enemy_name = '*';
        enemies[i].infected = false;
        enemies[i].transmission_radius = 3; // enemies skal kunne smitte hinanden
        //should they have different transmission radius or should we randomize it?

        //Generate enemies at a random position
        int valid_spawnpoint = 0;

        while (!valid_spawnpoint) {

            valid_spawnpoint = 1;

            enemies[i].column_x = rand() % (max_col - min_col + 1) + min_col;
            enemies[i].row_y = rand() % (max_row - min_row + 1) + min_row;

            //makes sure enemies don't generate on eachother
            for (int j = 0; j < i; j++) {
                if (enemies[i].column_x == enemies[j].column_x && enemies[i].row_y == enemies[j].row_y) {
                    valid_spawnpoint = 0;
                    break;
                }
            }
            //makes sure enemies don't spawn on player
            if (enemies[i].column_x == 1 && enemies[i].row_y == 1) {
                valid_spawnpoint = 0;
                break;
            }
            //Makes sure enemies don't spawn on goal
            if (enemies[i].column_x == 13 && enemies[i].row_y == 8) {
                valid_spawnpoint = 0;
                break;
            }
        }
    }
}

//how do we infect them(is they within the transmission radius?)
//here has to be player position instead of checking each point

void infection_status(Player current_player, Enemy enemies[]) {

    int d = 0;
//create player??? vi bruger aldrig current player -> skal rettes
    for (int i = 0; i < number_of_enemies; i++) {
        d = sqrt(pow(create_player().column_x - enemies[i].column_x, 2) +
                 pow(create_player().row_y - enemies[i].row_y, 2));
        if (d < transmission_radius_adjustment()) {
            enemies[i].infected = true;
        }
    }
}
//change the enemy color
//green = susceptible
//red = infected
// blue = recovered

int count_infected(Enemy enemies[]) {
    int infected_count = 0;
    for (int i = 0; i < number_of_enemies; i++) {
        if (enemies[i].infected == true) {

            infected_count++;
            //printf(RED "%c\n" RESET, enemies[i].enemy_name);
            //Sleep(900);

            //printf(BLUE "%c\n" RESET, enemies[i].enemy_name);
            
        } else {
            //printf(GREEN "%c\n" RESET, enemies[i].enemy_name);
        }
    }

    
    return infected_count;
}


