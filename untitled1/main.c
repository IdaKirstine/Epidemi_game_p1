//
// Created by Frede on 27-11-2026.
//
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "EndScreen.h"
#include "enemies.h"
#include "goal.h"
#include "Player.h"

#include "arena.h"


#include <ctype.h>

#define x_arena 10 //fælles defineret arena, bredde. TÆNKER AT NAVNET SKAL VÆRE I CAPS
#define y_arena 20 //fælles defineret arena,højde

char washed_hands; // A global variable used to store the user's answer and adjust the transmission radius.


// Function prototypes (moved out of main, but has to be moved into a .h)
int transmission_radius_adjustment(char hands);
int introduction ();
void clear_screen ();
int wash_hands ();
void print_arena (char arena[x_arena][y_arena]);

int main (void) {
    
        // big loop with restart
    //basically the loop condition is that if the player wants to restart
    // some end screen function returning int and returning false (0)
    //the loop should run
    while (end_screen_choice() != 1) {
        //print introduction
        //ask if want to wash hands
        // generate board
        
        //testing game loop the one with movement
        // this could be made an individual function. What do we think? 
        // it would be smart, and keep main more clean
        while (1) {
            /*check for user key movement
             *save the move
             *check for obstacles within circle
             *infect them
             *check if reached goal
             *if yes then cut to endscreen
             *update the player's position (draw them in their new position)
             *In that order more or less
            */
            _sleep(300); // The loop waits 300 ms before looping again. Part of stdlib library

        }
    }
   // here is different enemies and theirs position
    // they don't move
    Enemies enemies[5];
    create_enemies(enemies);
    while (infected_count <3) {

        printf("Enter movement (WASD):");
        scanf("%c", &movement_input);

        move_player(&current_player, movement_input);
        printf(" %d, %d\n", movement_input);
        // here we check how many enemies we infected
        infection_status(current_player, enemies);
        // here we changing the color of ones we infected
        infected_count = count_infected(enemies);
        //and here we compare player position, finish position and the number of infected
        int outcome = the_result(infected_count, current_player);

        //we have to call end screen only if outcome is 1 or 2
        //need to fix it later
        EndScreen(outcome);
    
    
    }   

    // this is a player's position, has to be from current_position from Daniel
   // int x = 3;
   // int y = 10;
    //insert .h
    
    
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



/*int main(void) {
    introduction();
    wash_hands ();
    print_arena();

    srand(time(NULL));
*/

    Player current_player = create_player();
    int infected_count = 0;
    char movement_input;

//I want this function to clear the terminal, so it looks nice. Help
//find universal method
void clear_screen () {
    printf("\033[1;1H\033[2J");
}

//Asking player if they want to wash their hands, if the player does then the function is true.
int wash_hands () {
    char hands;
    while (1) {
        printf("Will you wash your hands today? (y or n)\n");
        printf("Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m\n");//include color thing ask olha
        scanf("%c", &washed_hands);
        
        //scanf(" %c", &hands);

        // Mae, jeg kommenterer din code ud, og så laver jeg det om så jeg kan bruge dit svar i transmission radius

       /* if (hands == 'n') {
            return 0;
        }
        if (hands == 'y') {
            return 1; }*/
        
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


   
   

//har lidt rettet til, det her er en "ny" version, her er både Damiels, Mae og mine filler

// adjusts the transmission radius depending on whether the user washed their hands or not (Olha, you can use this in the distance calculator)
int transmission_radius_adjustment(char hands) {
    int radius = 3; // default radius

    if (hands == 'y') {
        radius = 1; // shirnk radius
        return radius;
    }
    if (hands == 'n') {
        return radius; // maintian original size
    }
}




   


    





