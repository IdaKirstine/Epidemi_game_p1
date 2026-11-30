//
// Created by Frede on 27-11-2026.
//
//we need two end screens, "You won" and "Game over"
//we need to use the number of lives, int parameter

#include <stdio.h>
#include "EndScreen.h"
#include "colors.h"

void EndScreen(int outcome) {
    printf("The outcome is %d\n", outcome);
    if (outcome == 1) {
        printf(GREEN"    YOU WON!\n Congratulations!\n" RESET);
    } else if (outcome == 2) {
        printf(RED"  GAME OVER\n"RESET);
    }
    // we have to design the screens
}
