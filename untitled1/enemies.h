//
// Created by Frede on 27-11-2026.
//
#ifndef UNTITLED_ENEMIES_H
#define UNTITLED_ENEMIES_H
#include <stdbool.h>

typedef struct {
    char enemy_name;
    int column_x;
    int row_y;
    bool infected;
} Enemies;

void create_enemies(Enemies enemies[]);

void infection_status(int x, int y, Enemies enemies[]);

int count_infected(Enemies enemies[]);
#endif //UNTITLED_ENEMIES_H
