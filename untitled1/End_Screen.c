//
// Created by Frede on 27-11-2026.
//
//we need two end screens, "You won" and "Game over"
//we need to use the number of lives, int parameter

#include <stdio.h>
#include "End_Screen.h"
#include "Colors.h"
#include <ctype.h>
#include "Game_board.h"


int EndScreen(int outcome) {

    //winner outcome
    if (outcome == 1) {
        printf(GREEN"    YOU WON!\n Congratulations!\n"RESET
                    "Chose to wash hands: %c\n"
                    "People infected: %d\n"
                    //"To restart press (R)\n"
                    //"To quit press (Q)\n"
                    ,WASHED_HANDS, INFECTED_COUNT);
    } else if (outcome == 2) { //loser outcome
        printf(RED"  GAME OVER\n"RESET
            "Chose to wash your hands: %c\n"
            "People infected: %d\n"
            "You infected too many people!\n",

            //"To restart press (R)\n"
            //"To quit press (Q)\n",
            WASHED_HANDS, INFECTED_COUNT);
        printf("Have an end note like: Notice how washing your hands made the game easier, why do you think that is?\n");
    }


    int result = restart();
    return result;

}

//funkction with user interaction to see if they want to restart the game
int restart() {
    char choice;

    while (1) {
        printf("To restart press (R)\n");
        printf("To quit press (Q)\n");
        scanf(" %c", &choice);

        switch (tolower(choice)) { //tolower() error handling
            case 'r': return 1; break;
            case 'q': return 0; break;
                default: printf("Invalid choice\n"); break;
        }

    }

}
