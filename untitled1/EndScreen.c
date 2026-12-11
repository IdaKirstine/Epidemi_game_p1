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


    //printf("The outcome is %d\n", outcome);
    if (outcome == 1) {
        printf(GREEN"    YOU WON!\n Congratulations!\n"RESET
                    "Chose to wash hands: %c\n"
                    "People infected: %d\n"
                    //"To restart press (R)\n"
                    //"To quit press (Q)\n"
                    ,WASHED_HANDS, INFECTED_COUNT);
    } else if (outcome == 2) {
        printf(RED"  GAME OVER\n"RESET
            "Chose to wash your hands: %c\n"
            "People infected: %d\n"
            "You infected too many people!\n",
            //"To restart press (R)\n"
            //"To quit press (Q)\n",
            WASHED_HANDS, INFECTED_COUNT);
    }

    int result = restart();
    return result;

}
int restart() {
    char choice;

    while (1) {
        printf("To restart press (R)\n");
        printf("To quit press (Q)\n");
        scanf(" %c", &choice);

        switch (choice) {

            case 'r': return 1; break;
            case 'q': return 0; break;
                default: printf("Invalid choice\n"); break;
        }

    }

}
