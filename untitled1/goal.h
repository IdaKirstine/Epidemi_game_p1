//
// Created by Frede on 27-11-2026.
//

#ifndef UNTITLED_GOAL_H
#define UNTITLED_GOAL_H

//define finish

typedef struct {
    char finish;
    int column_x;
    int row_y;
} Finish;

Finish the_coordinates(void);

int the_result(int infected_count, int x, int y);

#endif //UNTITLED_GOAL_H
