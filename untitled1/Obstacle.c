//
// Created by Frede on 27-11-2026.
//#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>
#include "Obstacle.h"
#include "Colors.h"
#include "Player.h"
#include <windows.h>
#include "Game_board.h"
#include <stdio.h>
#include <time.h>

//initialize obstacles
void create_obstacle(Obstacle obstacles[]) {
    // i am doing the for loop for making random numbers for obstacles position
    // i also gonna use srand for getting different numbers every time(in main)
    for (int i = 0; i < number_of_obstacles; i++) {
        //different max and min values depending on if row or column.
        //makes sure the obstacles doesnt spawn outside of the game board
        int min_row = 1;
        int max_row = y_arena - 2; //minus 2 because of border
        int min_col = 1;
        int max_col = x_arena - 2;

        obstacles[i].obstacle_name = '*';
        obstacles[i].infected = false;
        obstacles[i].recovered = false;
        obstacles[i].transmission_radius = 3; // obstacle have the ability to infect each other
        obstacles[i].infection_timestamp = 0; //setting timestamps to zero
        obstacles[i].exposure_timestamp = 0;



        //Generate obstacle at a random position
        int valid_spawnpoint = 0;

        while (!valid_spawnpoint) {
            valid_spawnpoint = 1;

            //generation of coordinate with rand()
            obstacles[i].column_x = rand() % (max_col - min_col + 1) + min_col;
            obstacles[i].row_y = rand() % (max_row - min_row + 1) + min_row;

            //makes sure obstacle don't generate on each other
            for (int j = 0; j < i; j++) {
                if (obstacles[i].column_x == obstacles[j].column_x && obstacles[i].row_y == obstacles[j].row_y) {
                    valid_spawnpoint = 0;
                    break;
                }
            }
            //makes sure obstacle don't spawn on player
            if (obstacles[i].column_x == 1 && obstacles[i].row_y == 1) {
                valid_spawnpoint = 0;
                break;
            }
            //Makes sure obstacle don't spawn on goal
            if (obstacles[i].column_x == 13 && obstacles[i].row_y == 8) {
                valid_spawnpoint = 0;
                break;
            }/*
            if (obstacles[i].column_x - obstacles[i].column_x &&
                obstacles[i].row_y - obstacles[i].row_y <
                obstacles[i].transmission_radius ) {
                obstacles[i].infected = true;
                }*/
        }
    }
}

// initialize global variable
int INFECTED_COUNT = 0;


//function for player to infect obstacle
void infection_status(Player current_player, Obstacle obstacles[]) {
    //radius of transmission cricle
    int radius = transmission_radius_adjustment();

    //loop through obstacles
    for (int i = 0; i < number_of_obstacles; i++) {
        //calculate the distance (in rows and colums) between the player and the obstacle
        int row_distance = current_player.row_y - obstacles[i].row_y;
        int column_distance = current_player.column_x - obstacles[i].column_x;

        //check if obstacle is within trans_circle with Pythagoras. return true or false
        int inside_range = row_distance * row_distance + column_distance * column_distance <=
            radius*radius;

        // check if the obstacle is inside the range, and currently isnt infected
        if (inside_range && !obstacles[i].infected) {
            obstacles[i].infected = true; //infect them
            obstacles[i].infection_timestamp = GetTickCount(); //timestamp from when the computer was turned on till now. (in ms)
            INFECTED_COUNT++;//increment counter for infected obstacles.

        }
    }
}

//function for obstacles to infect obstacles
void infection_status_obstacle( Obstacle obstacles[]) {
    //get obstacle transmisison radius
    int radius = obstacles[1].transmission_radius;

    DWORD current_time = GetTickCount(); //get a new timestamp from the computer start til current time.
    DWORD time_delay = 2000; //create a variable for ms delay

    //loop through the obstacles
    for (int i = 0; i < number_of_obstacles; i++) {
        //we have to check only infected obstacles
        if (obstacles[i].infected && !obstacles[i].recovered) {
            // loop through all obstacles again
            for (int j = 0; j < number_of_obstacles; j++) {

                //skipping its self, already infected and recovered obstacles
                if (i == j || obstacles[j].infected || obstacles[j].recovered) {
                    continue;
                }

                //calculate the distance between the obstacles
                int row_distance = obstacles[i].row_y - obstacles[j].row_y;
                int column_distance = obstacles[i].column_x - obstacles[j].column_x;

                //check if obstacle is within the obstacle transmission radius
                int inside_range_obstacle = row_distance * row_distance + column_distance * column_distance <=
                    radius * radius;



                    //check if the obstacle is inside the range
                    if (inside_range_obstacle) {
                        //check if the exposure_time is 0 = check if not infected.
                        if (obstacles[j].exposure_timestamp == 0) {
                            //set the timestamp to the "current time" (time from Computer start to now)
                            obstacles[j].exposure_timestamp = current_time;

                        }
                        // if the difference in ms is bigger or equal than the delay
                        if (current_time - obstacles[j].exposure_timestamp >= time_delay) {
                            //change infection status, infection_timestamo, and infected_count
                            obstacles[j].infected = true;
                            obstacles[j].infection_timestamp = current_time;
                            INFECTED_COUNT++;
                        }
                    }
                }

            }
        }
    }

// Update infection time and recover enemies
void update_infection_time(Obstacle obstacles[]) {

    //again using the current time and a delay
    DWORD current_time = GetTickCount();
    DWORD delayed_time = 5000;

        //loop through obstacles
        for (int i = 0; i < number_of_obstacles; i++) {
            if (obstacles[i].infected && !obstacles[i].recovered) {
                //if the obstacles are infected and not recovered, then check if the difference
                //in time from infection till now is bigger or equal to 5000ms
                if (current_time - obstacles[i].infection_timestamp >= delayed_time) {
                    //if yes then change recovered status till true.
                    obstacles[i].recovered = true;
                }

                //the reason the infection status is not changed, is because then you can infect the obstacles again,
                //which in this verison of the game is not a feature.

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

