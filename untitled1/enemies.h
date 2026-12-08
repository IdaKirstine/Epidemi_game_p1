//
// Created by Frede on 27-11-2026.
//
#ifndef UNTITLED_ENEMIES_H
#define UNTITLED_ENEMIES_H
#include <stdbool.h>
#include "Player.h"

#define number_of_enemies 5

typedef struct {
    char enemy_name;
    int column_x;
    int row_y;
    bool infected;
    int transmission_radius;
} Enemy;

void create_enemy(Enemy enemies[]);

void infection_status(Player current_player, Enemy enemies[], int r);


int count_infected(Enemy enemies[]);
#endif //UNTITLED_ENEMIES_H
