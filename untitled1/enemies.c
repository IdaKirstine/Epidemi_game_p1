//
// Created by Frede on 27-11-2026.
//
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include "enemies.h"
#include "colors.h"
//enemy creation(the array of enemies?)
//enemies place on the arena,randomize
//change E to stars
void create_enemies(Enemies enemies[]) {
    enemies[0].enemy_name = 'E';
    enemies[0].column_x = 2;
    enemies[0].row_y = 10;
    enemies[0].infected = false;

    enemies[1].enemy_name = 'E';
    enemies[1].column_x = 5;
    enemies[1].row_y = 5;
    enemies[1].infected = false;

    enemies[2].enemy_name = 'E';
    enemies[2].column_x = 7;
    enemies[2].row_y = 15;
    enemies[2].infected = false;

    enemies[3].enemy_name = 'E';
    enemies[3].column_x = 18;
    enemies[3].row_y = 16;
    enemies[3].infected = false;

    enemies[4].enemy_name = 'E';
    enemies[4].column_x = 13;
    enemies[4].row_y = 2;
    enemies[4].infected = false;
}

//how do we infect them(is they within the transmission radius?)
//here has to be player position instead of checking each point
//current player position
//enemies can infect each other
void infection_status(int x, int y, Enemies enemies[]) {
    double d;

    for (int i = 0; i < 5; i++) {
        d = sqrt(pow(x - enemies[i].column_x, 2) +
                 pow(y - enemies[i].row_y, 2));//pythagoras,radius def.
        if (d < 3) {
            enemies[i].infected = true;
        }
    }
}

//change the enemy color
//green=healthy
//red=infected
//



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
