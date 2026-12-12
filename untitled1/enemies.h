//
// Created by Frede on 27-11-2026.
//
#ifndef UNTITLED_ENEMIES_H
#define UNTITLED_ENEMIES_H
#include <stdbool.h>
#include "Player.h"


#define number_of_enemies 11

typedef struct {
    char enemy_name;
    int column_x;
    int row_y;
    bool infected;
    int transmission_radius;
} Enemy;

extern int INFECTED_COUNT;

void create_enemy(Enemy enemies[]);

void infection_status(Player current_player, Enemy enemies[]);

void infection_status_enemy( Enemy enemies[]);


int count_infected(Enemy enemies[]);
#endif //UNTITLED_ENEMIES_H
