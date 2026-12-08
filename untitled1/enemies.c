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
//enemy creation(the array of enemies?)
//enemies place on the arena
void create_enemy(Enemy enemies[]) {
    // i am doing the for loop for making random numbers for enemies position
    // i also gonna use srand for getting different numbers every time(in main)
    for (int i = 0; i < number_of_enemies; i++) {
        int min = 1;
        int max = 20;
        enemies[i].enemy_name = '*';
        enemies[i].column_x = rand() % (max - min + 1) + min;
        enemies[i].row_y = rand() % (max - min + 1) + min;
        enemies[i].infected = false;
        enemies[i].transmission_radius = 3; // enemies skal kunne smitte hinanden
        //should they have different transmission radius or should we randomize it?

        //make sure they dont generate on the goal or the player starting position
    }
}

//how do we infect them(is they within the transmission radius?)
//here has to be player position instead of checking each point

void infection_status(Player current_player, Enemy enemies[], int r) {
    r = transmission_radius_adjustment();
    int d = 0;
//create player??? vi bruger aldrig current player -> skal rettes
    for (int i = 0; i < number_of_enemies; i++) {
        d = sqrt(pow(create_player().column_x - enemies[i].column_x, 2) +
                 pow(create_player().row_y - enemies[i].row_y, 2));
        if (d < r) {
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
            Sleep(900);

            printf(BLUE "%c\n" RESET, enemies[i].enemy_name);
            
        } else {
            printf(GREEN "%c\n" RESET, enemies[i].enemy_name);
        }
    }
    printf("The number of infected enemies are: %d\n", infected_count);
    
    return infected_count;
}


