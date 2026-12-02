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


Finish the_coordinates(void) {
    const Finish finish_position = {.finish = 'F', .column_x = 20, .row_y = 20};
    return finish_position;
}
//set the points (lose), (won), (continue)
//count lives
//has to be dependent on where the player is
int the_result(int infected_count, Player current_player) {

    //we have to decide finish coordinates
    Finish finish_position = the_coordinates();
    //printf("Print Finish coordinates %d, %d\n", finish_position.row_y,
           //finish_position.column_x);

    //we have to compare the players position with finish position
    bool reached_finish =
            current_player.row_y == finish_position.row_y &&
            current_player.column_x == finish_position.column_x;
    //after that we are checking how many enemies we have infected yet, and if we are already at the finish
    if (infected_count > 2) {
        return 2;
    } else if (infected_count < 3 && reached_finish) {
        return 1;
    } else {
        return 0;
    }
}

