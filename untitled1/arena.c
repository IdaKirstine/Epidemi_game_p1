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
#include <conio.h>

char WASHED_HANDS;

void initialize_arena(char arena[y_arena][x_arena]){
    //assignment of the indexes with border!!!
    for (int i = 0; i < y_arena; i++) { //rows
        for (int j = 0; j < x_arena; j++) { //colums
            //if-statements to create the border defined with '#'
            if (i == 0 || i == y_arena - 1 || j == 0 || j == x_arena -1){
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
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},
};
*/


int introduction() {
    /* Instead of printing spaces we can define the sice of the terminal,
    that way we can make it print it exactly in the middle */
    char ready; 

    while (1) {
        printf(BOLD"-------------------------------------------------------------\n"RESET);
        printf(BOLD"                        Bacteria Bandits\n\n"RESET);
        printf("                            Play game?\n\n");
        printf("Press \033[32my \033[mfor \033[32myes!\n"
               "\033[mPress \033[31mn \033[mfor \033[31mno \033[m:(\n");
        printf(BOLD"-------------------------------------------------------------\n"RESET);
        scanf(" %c", &ready);

        if (tolower(ready) == 'n') {
            exit(0);
        }
        if (tolower(ready) == 'y') {
            return 1;
        }
    }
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
            scanf(" %c", &WASHED_HANDS);

            switch (tolower(WASHED_HANDS)) {
                case 'y': return  1;
                case 'n': return 0;
                default: printf("Invalid input! Choose either 'y' or 'n'\n");;
            }

        }
    }
}

//iterates through each element in the 2D array and prints
void generate_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[], Goal goal) {

    initialize_arena(arena);

//insert player into player's position
    arena[current_player.row_y][current_player.column_x] = 'P';

    //insert enemies
    for (int i = 0; i < number_of_enemies; i++){
        arena[enemies[i].row_y][enemies[i].column_x] = enemies[i].enemy_name;
        }

    //for generation of goal
    arena[goal.row_y][goal.column_x] = goal.goal_symbol;


    system("cls");

}


//prints arena, iterates through each index in 2D array and prints it
void print_arena(char arena[y_arena][x_arena], Player current_player, Enemy enemies[]) {
    printf("\e[?25l"); // hide cursor

    for (int i = 0; i < y_arena; i++) {
        for (int j = 0; j < x_arena; j++) {

            //find radius of transmission cricle
            int radius_tran_cirle = transmission_radius_adjustment();

            //calculate distance from player to (i,j) coordinates (for transmission circle)
            int row_distance = i - current_player.row_y;
            int column_distance = j - current_player.column_x;

            //check if position inside range (Pythagoras) a^2 +b^2 = c^2- returnere (1)T or (0)F
            int inside_range = row_distance * row_distance + column_distance * column_distance <=
                radius_tran_cirle * radius_tran_cirle;

            //tjek if element in position (i,j) is an enemy
            if (arena[i][j] == '*') {

                //initializr the infection status as false.
                int infected = false;
                for (int e = 0; e < number_of_enemies; e++) {
                    //Loop through each enemy and tjeck if their coordinates and (i,j) match
                    if (enemies[e].row_y == i && enemies[e].column_x == j) {
                        //if true retrieve enemy infection status.
                        //this makes sure that the enemy can only be infected once.
                        infected = enemies[e].infected;
                        break; //stop searching when matched enemy is found.
                    }
                    // Recovered enemy = BLUE
                        if (enemies[e].recovered) {

                            printf(BLUE" %c"RESET,
                                   arena[i][j]);
                        }

                        // Infected enemy = RED
                        else if (enemies[e].infected) {

                            printf(RED" %c"RESET,
                                   arena[i][j]);
                        }

                        // Susceptible enemy = GREEN
                        else {

                            printf(GREEN" %c"RESET,
                                   arena[i][j]);
                        }
            } //if the element in position (i,j) is P; then print the red player symbol
            else if (arena[i][j] == 'P') {
                printf(RED" %c"RESET, arena[i][j]);
            }
            else if (inside_range && arena[i][j] == ' ') { // if inside_range: T, and coordinates is empty space, then print transmission circle
                printf(" -");
            }  
            else {
                printf(" %c", arena[i][j]);
            }//makes the rows and columns
        } printf("\n");
    }

}
