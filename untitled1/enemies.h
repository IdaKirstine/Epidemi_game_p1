//
// Created by Frede on 27-11-2026.
//
#ifndef UNTITLED_ENEMIES_H
#define UNTITLED_ENEMIES_H
#include <stdbool.h>
#include "Player.h"

typedef struct {
    char enemy_name;
    int column_x;
    int row_y;
    bool infected;
    int transmission_radius;
} Enemies;

void create_enemies(Enemies enemies[]);

void infection_status(Player current_player, Enemies enemies[]);

int count_infected(Enemies enemies[]);
#endif //UNTITLED_ENEMIES_H
