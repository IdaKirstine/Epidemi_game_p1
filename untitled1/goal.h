//
// Created by Frede on 27-11-2026.
//

#ifndef UNTITLED_GOAL_H
#define UNTITLED_GOAL_H
#include "Player.h"

//define finish

typedef struct {
    char goal_symbol;
    int column_x;
    int row_y;
} Goal;

Goal goal_coordinates(void);
int reached_goal(Player current_player, Goal goal_position);


//int the_result(int infected_count, Player current_player);

int count_lives(int infected_count);
void display_lives(int lives);
int the_result(int infected_count, Player current_player);


#endif //UNTITLED_GOAL_H
