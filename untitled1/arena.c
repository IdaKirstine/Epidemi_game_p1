//
// Created by Frede on 30-11-2026.
//
#include "colors.h"
#include "arena.h"
#include "enemies.h"
#include "goal.h"
#include "player.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


void initialize_arena(char arena[x_arena][y_arena]){
    //assignment of the indexes with border!!!
    for (int i = 0; i < x_arena; i++) { //rows
        for (int j = 0; j < y_arena; j++) { //colums
            //if-statements to create the border defined with '#'
            if (i == 0 || i == x_arena - 1 || j == 0 || j == y_arena -1){
                arena[i][j] = '#';
            }
            else {
                arena[i][j] = ' ';
            }
        }
    }
}   

/*
char arena[x_arena][y_arena] = {
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '-'},
    {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-', '-'},
};
*/





int introduction() {
    /* Instead of printing spaces we can define the sice of the terminal,
    that way we can make it print it exactly in the middle */
    char ready; //manipulate to lower,case letters, islower, include how to play game

    while (1) {
        printf("BOLD-------------------------------------------------------------\nRESET");
        printf("BOLD                         Game NameRESET");
        printf(
            "        Play game? Press GREENyRESET for GREENyes!RESET, Press REDnRESET for REDnoRESET :(\n");
        printf("BOLD-------------------------------------------------------------\nRESET");
        scanf(" %c", &ready);

        if (tolower(ready) == 'n') {
            exit(0);
        }
        if (tolower(ready) == 'y') {
            return 1;
        }
    }
}

//I want this function to clear the terminal, so it looks nice. Help
//find universal method
//rettes til det virker
void clear_screen() {
    printf("\033[1;1H\033[2J");
}

// Introduces the game, how to move and what the goal is.
//Should we talk about how handwashing affects the transmissionradius - I think it makes more sense to put it at then end.
// "Have an end note like: Notice how washing your hands made the game easier, why do you think that is?"
int game_instructions() {
    char ready;

    while (1) {
        printf("The point of the game is to illustrate the spread of bacteria during an epidemic.\n"
               "Your character is infected and shown as a (P). To move left press a, to move right press d, to move upwards press w and to move downwards press s.\n"
               "Be careful when you move, if you get to close to the enemies, you will infect them and loose a life\n"
               "To win the game you want to reach the goal (g), while infecting no more than 3 people.\n"
               "When you are ready to start the game, press r\n");
        scanf(" %c", &ready);
        if (tolower(ready) == 'r') {
            return 1;
        }
    }
}

//Asking player if they want to wash their hands, if the player does then the function is true.
int wash_hands() {

    while (1) {
        printf("Will you wash your hands today?\n");
        printf("Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m\n");

        // loop to check the input, and handle invalid input, and give the user as many times to answer either 'y' or 'n'
        while (1) {
            scanf(" %c", &washed_hands);

            switch (tolower(washed_hands)) {
                case 'y': return  1;
                case 'n': return 0;
                default: printf("Invalid input! Choose either 'y' or 'n'\n");;
            }

        }
    }
}

//iterates through each element in the 2D array and prints
void print_arena(char arena[x_arena][y_arena], Player current_player, Enemy enemies[]) {
    char temp_arena[x_arena][y_arena];

    //copy arena into temp_arena
    for (int i = 0; i < 10; i++) { //rows
        for (int j = 0; j < 20; j++) { //colums
            temp_arena[i][j] = arena[i][j];
        }
    }

//insert player into player's position
    temp_arena[current_player.row_y][current_player.column.x] = 'REDP';

    //insert enemies
    for (int i = 0; i < number_of_enemies; i++){
        temp_arena[enemies[i].row_y][enemies[i].column_x] = enemies[i].enemy_name;
        }

    //for generation of goal
    Finish goal = the_coordinates();
    temp_arena[goal.row_y][goal.column_x] = goal.finish;

    clear_screen();
}

    

//måske farveskift herunder?
//idk der mangler i hvertfald ting her



/*
//prints arena, 3 int, first x, then y, k=stacking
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
}*/
