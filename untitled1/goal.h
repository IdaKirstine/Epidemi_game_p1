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

int count_lives(int infected_count);

int the_result(int infected_count, Player current_player);

#endif //UNTITLED_GOAL_H
