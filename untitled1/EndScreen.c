//
// Created by Frede on 27-11-2026.
//
//we need two end screens, "You won" and "Game over"
//we need to use the number of lives, int parameter

#include <stdio.h>
#include "EndScreen.h"
#include "colors.h"
#include <ctype.h>
#include "arena.h"


int EndScreen(int outcome) {
    char choice;

    printf("The outcome is %d\n", outcome);
    if (outcome == 1) {
        printf(GREEN"    YOU WON!\n Congratulations!\n"RESET
                    "Chose to wash hands: %c\n"
                    "People infected: %d\n"
                    "To restart press (R)\n"
                    "To quit press (Q)\n"
                    ,wash_hands(), count_infected);
    } else if (outcome == 2) {
        printf(RED"  GAME OVER\n"RESET
            "Chose to wash your hands: %c\n"
            "People infected: %d\n"
            "You infected too many people!"
            "To restart press (R)\n"
            "To quit press (Q)\n",
            wash_hands(), count_infected);
    }
    do {
        scanf(" %c", &choice);

        if (tolower(choice) == 'r') {
            return 1;
        }
        if (tolower(choice) == 'q') {
            return 0;
        }
    } while (1);
}
