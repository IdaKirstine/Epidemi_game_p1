//
// Created by Frede on 27-11-2026.
//
/* game condition:
 * player has infected 3> persons - lose
 * player has infected <3 persons - continue
 * player has infected <3 persons and come to the finish - won*/

#include <stdbool.h>
#include "goal.h"
#include "Player.h"
#include <stdio.h>
#include "colors.h"

// initialize the goal "object" and set fixed coordinates and symbol
Goal goal_coordinates(void) {
    const Goal goal_position = {.goal_symbol = 'G', .column_x = 25, .row_y = 17};
    return goal_position;
}
//set the points (lose), (won), (continue)

// Count how many lives the player has left
int count_lives(int infected_count) {
    int lives = 3 - infected_count;

    if (lives < 0) {
        lives = 0;
    }
    return lives;
}

//Display remaining lives in the upper-right corner
void display_lives(int lives) {

    // Move cursor to row 1, column 17
    printf("\033[1;46H");

    printf("Lives: ");

    for (int i = 0; i < lives; i++) {
        printf(RED " \xE2\x99\xA5" RESET);
    }
    printf("\n");

}

//has to be dependent on where the player is

//splittes i 2: en til liv, og en til reached goal
int reached_goal(Player current_player, Goal goal_position){
// compare the player's coordinates, with the goal's coordinates
    if (current_player.row_y == goal_position.row_y && current_player.column_x == goal_position.column_x) {
        return 1; //true, the goal has been reached by the player.
    }
    return 0;
}


/* SKAL VÆRE I LIV FUNKTION
int the_result(int infected_count, Player current_player) {

    
    //printf("Print Finish coordinates %d, %d\n", finish_position.row_y,
           //finish_position.column_x);
    //after that we are checking how many enemies we have infected yet, and if we are already at the finish
    if (infected_count > 2) {
        return 2;
    }
    if (infected_count < 3 && reached_finish) {
        return 1;
    }

    return 0;

}
*/
