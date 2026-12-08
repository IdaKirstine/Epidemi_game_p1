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
//enemy creation(the array of enemies?)
//enemies place on the arena
void create_enemies(Enemies enemies[]) {
    // i am doing the for loop for making random numbers for enemies position
    // i also gonna use srand for getting different numbers every time(in main)
    for (int i = 0; i < 5; i++) {
        int min = 1;
        int max = 20;
        enemies[i].enemy_name = '*';
        enemies[i].column_x = rand() % (max - min + 1) + min;
        enemies[i].row_y = rand() % (max - min + 1) + min;
        enemies[i].infected = false;
        //should they have different transmission radius or should we randomize it?
    }
}

//how do we infect them(is they within the transmission radius?)
//here has to be player position instead of checking each point
// skal også tage transmisison radius som input, fordi hvis den ændre sig så skal d også tage højde fpr forskellige værider -> rettes
void infection_status(Player current_player, Enemies enemies[]) {
    double d;
//create player??? vi bruger aldrig current player -> skal rettes
    for (int i = 0; i < 5; i++) {
        d = sqrt(pow(create_player().column_x - enemies[i].column_x, 2) +
                 pow(create_player().row_y - enemies[i].row_y, 2));
        if (d < 3) {
            enemies[i].infected = true;
        }
    }
}
//change the enemy color
//green = healthy
//red = infected

// this needs to be changes to count how many we have infected -> using the function ovenover and the transmission circle
// we also need a seperate function or maybe in this to change the color over time or iterations -> rettes
int count_infected(Enemies enemies[]) {
    int infected_count = 0;
    for (int i = 0; i < 5; i++) {
        if (enemies[i].infected == true) {
            infected_count++;
            printf(RED "%c\n" RESET, enemies[i].enemy_name);
        } else {
            printf(GREEN "%c\n" RESET, enemies[i].enemy_name);
        }
    }
    printf("The number of infected enemies are: %d\n", infected_count);
    //connect to goal.c
    return infected_count;
}
