//
// Created by Frede on 30-11-2026.
//

#ifndef UNTITLED_ARENA_H
#define UNTITLED_ARENA_H

#include "Player.h"
#include "enemies.h"
#include "goal.h"

// defined rows of arena (height)
#define x_arena 30

// defined columns of arena (width)
#define y_arena 20

extern char WASHED_HANDS;

int introduction();
int game_instructions();
int wash_hands();
void initialize_arena(char arena[y_arena][x_arena]);
void generate_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[], Goal goal);
void print_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[]);
#endif //UNTITLED_ARENA_H
