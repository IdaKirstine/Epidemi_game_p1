//
// Created by Frede on 30-11-2026.
//

#ifndef UNTITLED_ARENA_H
#define UNTITLED_ARENA_H

#include "Player.h"
#include "Obstacle.h"
#include "Goal.h"

// defined rows of game_board (height)
#define x_arena 30

// defined columns of game_board (width)
#define y_arena 20

extern char WASHED_HANDS; //global variable to save the users input

int introduction();
int game_instructions();
int wash_hands();
void initialize_game_board(char game_board[y_arena][x_arena]);
void generate_game_board(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacles[], Goal goal);
void print_game_board(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacles[]);
#endif //UNTITLED_ARENA_H
