//
// Created by Frede on 30-11-2026.
//

#ifndef UNTITLED_ARENA_H
#define UNTITLED_ARENA_H

#include "Player.h"
#include "enemies.h"
#include "goal.h"

// defined rows of arena (height)
#define x_arena 20

// defined columns of arena (width)
#define y_arena 10

extern char washed_hands;

int introduction();
int game_instructions();
int wash_hands();
void initialize_arena(char arena[y_arena][x_arena]);
void generate_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[], Goal goal);
void print_arena(char arena[y_arena][x_arena], PLayer current_player);
#endif //UNTITLED_ARENA_H
