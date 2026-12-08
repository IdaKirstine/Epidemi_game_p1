//
// Created by Frede on 30-11-2026.
//

#ifndef UNTITLED_ARENA_H
#define UNTITLED_ARENA_H
// defined rows of arena (height)
#define x_arena 20

// defined columns of arena (width)
#define y_arena 10


char washed_hands;
int introduction ();
//void clear_screen ();
int game_instructions ();
int wash_hands ();
void generate_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[]);
void print_arena(char arena[y_arena][x_arena]);
#endif //UNTITLED_ARENA_H
