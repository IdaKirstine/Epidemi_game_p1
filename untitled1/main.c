#include <stdlib.h>
#include <stdio.h>
#include "EndScreen.h"
#include "enemies.h"
#include "goal.h"
#include "Player.h"

#define x_arena 10 //fælles defineret arena, bredde
#define y_arena 20 //fælles defineret arena,højde

int main (void) {
    // this is a player's position, has to be from current_position from Daniel
   // int x = 3;
   // int y = 10;
    //insert .h
    int introduction ();
    void clear_screen ();
    int wash_hands ();
    void print_arena (char arena[x_arena][y_arena]);
    
    //til PLayer_creation:
    Player current_player=create_player(); //current_player is set to create_player from Player_creation

    //til Player_movement, nix pille:
    char movement_input;     //variable for input
    scanf(" %c", &movement_input); //input is scanned and is saved in input, space eliminates possible whitespace
    move_player(&current_player,movement_input);//move_player funktion,input and current player send with
    
    // Gameboard:
    // I just decided on the size, this can totally be changed later
    //make function generate_arena
    char arena[x_arena][y_arena] = {
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
        {'-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-','-'},
    };

    return 0;
    }

    //This function introduces the game and prints the starting screen.
int introduction () {
    /* Instead of printing spaces we can define the sice of the terminal,
    that way we can make it print it exactly in the middle */
    char ready;//manipulate to lower,case letters, islower, include how to play game

    while (1) {

        printf("\033[1m-------------------------------------------------------------\n\033[m");
        printf("\033[1m                         Game Name\n\033[m");
        printf("        Play game? Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m :(\n");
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
void clear_screen () {
    printf("\033[1;1H\033[2J");
}

//Asking player if they want to wash their hands, if the player does then the function is true.
int wash_hands () {
    char hands;
    while (1) {
        printf("Will you wash your hands today?\n");
        printf("Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m\n");//include color thing ask olha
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
void print_arena (char arena[x_arena][y_arena]) {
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

    // here is different enemies and theirs position
    // they don't move
    Enemies enemies [5];
    create_enemies(enemies);
    // here we check how many enemies we infected
    infection_status(x, y, enemies);
    // here we changing the color of ones we infected
    int infected_count = count_infected(enemies);
    //and here we compare player position, finish position and the number of infected
    int outcome = the_result(infected_count, x, y);

    //we have to call end screen only if outcome is 1 or 2
    //need to fix it later
    EndScreen(outcome);
}
   





   


    




