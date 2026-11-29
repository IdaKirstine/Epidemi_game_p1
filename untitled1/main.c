//
// Created by Frede on 27-11-2026.
//
#include <stdio.h>
#include "EndScreen.h"
#include "enemies.h"
#include "goal.h"


int main (void) {
    // this is a player's position, has to be from current_position from Daniel
    int x = 3;
    int y = 10;
    // here is different enemies and theirs position
    // they don't move
    Enemies enemies [5];
    create_enemies(enemies);
    // here we check how many enemies we infected
    infection_status(x, y, enemies);
    // here we changing the color of ones we infected
    int infected_count = count_infected(enemies);
    //and here we compare player position, finish position and the number of infected
    int outcome = the_result(infected_count, x, y);

    //we have to call end screen only if outcome is 1 or 2
    //need to fix it later
    EndScreen(outcome);
    return 0;
}