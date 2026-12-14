//
// Created by Frede on 27-11-2026.
//#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include "enemies.h"
#include "colors.h"
#include "Player.h"
#include <windows.h>
#include "arena.h"
#include <stdio.h>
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
        enemies[i].transmission_radius = 2; // enemies skal kunne smitte hinanden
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
            if (enemies[i].column_x - enemies[i].column_x &&
                enemies[i].row_y - enemies[i].row_y <
                enemies[i].transmission_radius ) {
                enemies[i].infected = true;
                }
        }
    }
}
int INFECTED_COUNT = 0;

//how do we infect them(is they within the transmission radius?)
//here has to be player position instead of checking each point

void infection_status(Player current_player, Enemy enemies[]) {
    //radius of transmission cricle
    int radius = transmission_radius_adjustment();

    //loop through enemies
    for (int i = 0; i < number_of_enemies; i++) {
        //calculate the distance (in rows and colums) between the player and the enemy
        int row_distance = current_player.row_y - enemies[i].row_y;
        int column_distance = current_player.column_x - enemies[i].column_x;

        //check if enemy is within trans circle with Pythagoras. return true or false
        int inside_range = row_distance * row_distance + column_distance * column_distance <=
            radius*radius;

        // check if the enemy is inside the range, and currently isnt infected
        if (inside_range && !enemies[i].infected) {
            enemies[i].infected = true; //infect them (makes sure that they are only infected once
            INFECTED_COUNT++; //increment counter for infected enemies.
        }
    }
}

void infection_status_enemy( Enemy enemies[]) {
    int radius = transmission_radius_adjustment();
    //loop through the enemies
    for (int i = 0; i < number_of_enemies; i++) {
        //we have to check only infected enemies
        if (!enemies[i].infected) {
            continue;
        }
        for (int j = 0; j < number_of_enemies; j++) {
            //we dont need to compare the enemy with itself
            if (i==j || enemies[i].infected) {
                continue;
            }
            //calculate the distance between the enemies
            int row_distance = enemies[i].row_y - enemies[j].row_y;
            int column_distance = enemies[i].column_x - enemies[j].column_x;
            //check if enemy is within the transmission radius
            int inside_range = row_distance * row_distance + column_distance * column_distance <=
                radius*radius;
            //check if the enemy is inside the range and not infected yet
            if (inside_range && !enemies[i].infected) {
                enemies[i].infected = true;
                INFECTED_COUNT++;
            }
        }
    }
}
// Update infection time and recover enemies
void update_infection_time(Enemy enemies[]) {

    for (int i = 0; i < number_of_enemies; i++) {

        if (enemies[i].infected) {

            enemies[i].infection_time++;

            // Recover after 5 updates
            if (enemies[i].infection_time >= 5) {

                enemies[i].infected = false;
                enemies[i].recovered = true;
            }
        }
    }
}
    //for (int i = 0; i < number_of_enemies; i++) {
        //d = sqrt(pow(current_player.column_x - enemies[i].column_x, 2) +
                 //pow(current_player.row_y - enemies[i].row_y, 2));
        //if (d < transmission_radius_adjustment()) {
            //enemies[i].infected = true;

            //return 1;
        //}


    //}


//change the enemy color
//green = susceptible
//red = infected
// blue = recovered
/* jeg har kommenteret denne kode ud fordi lige nu tæller dne kun, og det kunne den løkke vi har i funktionen
 * lige så godt ogs gøee
int count_infected(Enemy enemies[]) {
    for (int i = 0; i < number_of_enemies; i++) {
        if (enemies[i].infected == true) {
            //infected_count++;
            INFECTED_COUNT++;
            //moved to different color function
            //printf(RED "%c\n" RESET, enemies[i].enemy_name);
            //Sleep(900);

            //printf(BLUE "%c\n" RESET, enemies[i].enemy_name);
            
        } //else {
            //printf(GREEN "%c\n" RESET, enemies[i].enemy_name);

    }
    return INFECTED_COUNT;
}
*/

