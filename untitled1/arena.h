//
// Created by Frede on 30-11-2026.
//

#ifndef UNTITLED_ARENA_H
#define UNTITLED_ARENA_H
// defined rows of arena (height)
#define x_arena 10

// defined columns of arena (width)
#define y_arena 20


char washed_hands;
int introduction ();
void clear_screen ();
int game_instructions ();
int wash_hands ();
void print_arena(char arena[x_arena][y_arena], Player current_player, Enemies enemies[]);
#endif //UNTITLED_ARENA_H
