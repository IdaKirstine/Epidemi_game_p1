//
// Created by Frede on 27-11-2026.
//

#ifndef UNTITLED_GOAL_H
#define UNTITLED_GOAL_H
#include "Player.h"

//define finish

typedef struct {
    char finish;
    int column_x;
    int row_y;
} Finish;

Finish the_coordinates(void);
int reached_goal(Player current_player, Finish finish_position);

int the_result(int infected_count, Player current_player);

#endif //UNTITLED_GOAL_H
