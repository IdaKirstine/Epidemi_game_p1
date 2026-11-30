//
// Created by Frede on 27-11-2026.
//
/* game condition:
 * player has infected 3> persons - lose
 * player has infected <3 persons - continue
 * player has infected <3 persons and come to the finish - won*/

#include <stdbool.h>
#include <stdio.h>
#include "goal.h"


Finish the_coordinates(void) {
    const Finish finish_position = {.finish = 'F', .column_x = 20, .row_y = 20};

    return finish_position;
}

//set the points (lose), (won), (continue)
//count lives
//has to be dependent on where the player is
int the_result(int infected_count, int x, int y) {
    //bool reached_finish = false;
    //we have to decide finish coordinates
    Finish finish_position = the_coordinates();
    printf("Print Finish coordinates %d, %d\n", finish_position.row_y,
           finish_position.column_x);

    //we have to compare the players position with finish position
    bool reached_finish =
            y == finish_position.row_y &&
            x == finish_position.column_x;
    if (infected_count > 2) {
        return 2;//lost
    } else if (infected_count < 3 && reached_finish) {
        return 1;//won
    } else {
        return 0;//continue playing, maybe
    }
}
