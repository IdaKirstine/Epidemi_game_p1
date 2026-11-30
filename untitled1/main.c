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



int main(void) {
    introduction();
    wash_hands ();
    print_arena();

    srand(time(NULL));

    Player current_player = create_player();
    int infected_count = 0;
    char movement_input;

    // here is different enemies and theirs position
    // they don't move
    Enemies enemies[5];
    create_enemies(enemies);
    while (infected_count <3) {

        printf("Enter movement (WASD):");
        scanf("%c", &movement_input);

        move_player(&current_player, movement_input);
        printf(" %d, %d\n", movement_input);
        // here we check how many enemies we infected
        infection_status(current_player, enemies);
        // here we changing the color of ones we infected
        infected_count = count_infected(enemies);
        //and here we compare player position, finish position and the number of infected
        int outcome = the_result(infected_count, current_player);

        //we have to call end screen only if outcome is 1 or 2
        //need to fix it later
        EndScreen(outcome);
    }
    return 0;
}
//har lidt rettet til, det her er en "ny" version, her er både Damiels, Mae og mine filler