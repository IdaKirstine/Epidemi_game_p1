//
// Created by Frede on 30-11-2026.
//
 #include "Colors.h"
#include "Game_board.h"
#include "Obstacle.h"
#include "Goal.h"
#include "Player.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <conio.h>

char WASHED_HANDS;

void initialize_game_board(char game_board[y_arena][x_arena]){
    //initializing of the indexes with border!!!
    //loop through entire matrix
    for (int i = 0; i < y_arena; i++) { //rows
        for (int j = 0; j < x_arena; j++) { //colums
            //if-statements to create the border (outer rows and columns) defined with '#'
            if (i == 0 || i == y_arena - 1 || j == 0 || j == x_arena -1){
                game_board[i][j] = '#';
            }
            else {
                game_board[i][j] = ' ';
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

//prints introduction screen and asks if player is ready to play
int introduction() {
    char ready; 

    while (1) {
        printf(BOLD"-------------------------------------------------------------\n"RESET);
        printf(BOLD"                        Bacteria Bandits\n\n"RESET);
        printf("                            Play game?\n\n");
        printf("Press \033[32my \033[mfor \033[32myes!\n"
               "\033[mPress \033[31mn \033[mfor \033[31mno \033[m:(\n");
        printf(BOLD"-------------------------------------------------------------\n"RESET);
        scanf(" %c", &ready);

        if (tolower(ready) == 'n') { //tolower error handeling
            exit(0);
        }
        if (tolower(ready) == 'y') {
            return 1;
        }
    }
}


// Introduces the game, how to move and what the goal is.

int game_instructions() {
    char ready;

    //introduction text + how to play
    while (1) {
        printf("The point of the game is to illustrate the spread of bacteria during an epidemic.\n"
               "Your character is infected and shown as a (P). To move left press a, to move right press d, to move upwards press w and to move downwards press s.\n"
               "Be careful when you move, if you get to close to the enemies, you will infect them and loose a life\n"
               "To win the game you want to reach the goal (G), while infecting no more than 3 people.\n"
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
            scanf(" %c", &WASHED_HANDS); //assign global variable to input

            switch (tolower(WASHED_HANDS)) {
                case 'y': return  1;
                case 'n': return 0;
                default: printf("Invalid input! Choose either 'y' or 'n'\n");; //error handeling
            }

        }
    }
}

//generates the game elements onto the game board.
void generate_game_board(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacles[], Goal goal) {
    //initialize a empty board first.
    initialize_game_board(game_board);

//insert player into player's position
    game_board[current_player.row_y][current_player.column_x] = 'P';

    //insert obstacles
    for (int i = 0; i < number_of_obstacles; i++){
        game_board[obstacles[i].row_y][obstacles[i].column_x] = obstacles[i].obstacle_name;
    }

    //for generation of goal
    game_board[goal.row_y][goal.column_x] = goal.goal_symbol;


    system("cls"); //clear screen

}


//prints arena, iterates through each index in 2D array and prints it + calculate transmission circle position
void print_game_board(char game_board[y_arena][x_arena], Player current_player, Obstacle obstacles[]) {
    printf("\e[?25l"); // hide cursor

    //loop through each row and column
    for (int i = 0; i < y_arena; i++) {
        for (int j = 0; j < x_arena; j++) {

            //find radius of transmission cricle
            int radius_tran_cirle = transmission_radius_adjustment();

            //calculate distance from player to (i,j) coordinates (for transmission circle)
            int row_distance = i - current_player.row_y;
            int column_distance = j - current_player.column_x;

            //check if position inside range (Pythagoras) a^2 +b^2 = c^2- return (1)T or (0)F
            int inside_range = row_distance * row_distance + column_distance * column_distance <=
                radius_tran_cirle * radius_tran_cirle;

            //check if element in position (i,j) is an obstacle
            if (game_board[i][j] == '*') {

                //initializr variables for the infection and recovery status as false.
                int infected = false;
                int recovered = false;
                for (int e = 0; e < number_of_obstacles; e++) {
                    //Loop through each obstacle and check if their coordinates and (i,j) match
                    if (obstacles[e].row_y == i && obstacles[e].column_x == j) {
                        //if true retrieve obstacle infection and recovery status.
                        infected = obstacles[e].infected;
                        recovered = obstacles[e].recovered;
                        break; //stop searching when matched obstacle is found.
                    }
                }//if the obstacle is infected and has not recovered, print symbol in red
                if (infected && recovered == false) {
                    printf(RED" %c" RESET, game_board[i][j]);
                    //printf(" %d", INFECTED_COUNT); error handeling code
                }
                else if (infected && recovered) { // if obstacle is infected and recovered print symbol in blue (see obstacle.c)
                    printf(BLUE" %c" RESET, game_board[i][j]);
                }//otherwise print obstacle in green (susceptible)
                else{
                    printf(GREEN" %c"RESET, game_board[i][j]);
                }
            } //if the element in position (i,j) is P; then print the red player symbol
            else if (game_board[i][j] == 'P') {
                printf(RED" %c"RESET, game_board[i][j]);
            }
            else if (inside_range && game_board[i][j] == ' ') { // if inside_range: T, and coordinates is empty space, then print transmission circle
                printf(" -");
            }  
            else {
                printf(" %c", game_board[i][j]);
            }
        } printf("\n");//makes the rows and columns
    }

}
