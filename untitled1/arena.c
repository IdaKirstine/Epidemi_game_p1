//
// Created by Frede on 30-11-2026.
//

#include "arena.h"
#include <stdio.h>
#include <stdlib.h>

char arena[x_arena][y_arena] = {
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
};

int introduction() {
    /* Instead of printing spaces we can define the sice of the terminal,
    that way we can make it print it exactly in the middle */
    char ready; //manipulate to lower,case letters, islower, include how to play game

    while (1) {
        printf("\033[1m-------------------------------------------------------------\n\033[m");
        printf("\033[1m                         Game Name\n\033[m");
        printf(
            "        Play game? Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m :(\n");
        printf("\033[1m-------------------------------------------------------------\n\033[m");
        scanf(" %c", &ready);

        if (ready == 'n') {
            exit(0);
        }
        if (ready == 'y') {
            return 1;
        }
    }
}

//I want this function to clear the terminal, so it looks nice. Help
//find universal method
void clear_screen() {
    printf("\033[1;1H\033[2J");
}

//Asking player if they want to wash their hands, if the player does then the function is true.
int wash_hands() {
    char hands;
    while (1) {
        printf("Will you wash your hands today?\n");
        printf("Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m\n");
        //include color thing ask olha
        scanf(" %c", &hands);
        //islower
        if (hands == 'n') {
            return 0;
        }
        if (hands == 'y') {
            return 1;
        }
    }
}

//prints arenq, 3 int, first x, then y,k=stacking
void print_arena(void) {
    int i, j, k = 0;
    for (i = 0; i < x_arena; i++) {
        for (j = 0; j < y_arena; j++) {
            printf(" %c", arena[i][j]);
            k++;
            if (k % 20 == 0) {
                printf("\n");
            }
        }
    }
}
