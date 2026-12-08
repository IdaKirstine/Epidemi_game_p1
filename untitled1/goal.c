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
    const Finish finish_position = {.finish = 'G', .column_x = 20, .row_y = 20};
    return finish_position;
}
//set the points (lose), (won), (continue)
//count lives
//has to be dependent on where the player is

//splittes i 2: en til liv, og en til reached goal
int reached_goal(Player current_player, Finish finish_position){
// compare the player's coordinates, with the goal's coordinates
    if (current_player.row_y == finish_position.row_y && current_player.column_x == finish_position.column_x){
        return 1; //true, the goal has been reached by the player.

    return 0;
}



int the_result(int infected_count, Player current_player) {

    //we have to decide finish coordinates
    Finish finish_position = the_coordinates(); // over i print arena
    //printf("Print Finish coordinates %d, %d\n", finish_position.row_y,
           //finish_position.column_x);

    //we have to compare the players position with finish position
  /*  bool reached_finish =
            current_player.row_y == finish_position.row_y &&
            current_player.column_x == finish_position.column_x;*/
    //after that we are checking how many enemies we have infected yet, and if we are already at the finish
    if (infected_count > 2) {
        return 2;
    }
    if (infected_count < 3 && reached_finish) {
        return 1;
    }

    return 0;

}

