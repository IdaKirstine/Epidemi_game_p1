#include <stdio.h>
#include <stdlib.h>

int introduction ();
void clear_screen ();
int wash_hands ();
void print_arena (char arena[10][20]);

int main(void) {
    // Gameboard:
    // I just decided on the size, this can totally be changed later
    char arena[10][20] = {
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

}


//This function introduces the game and prints the starting screen.
int introduction () {
    /* Instead of printing spaces we can define the sice of the terminal,
    that way we can make it print it exactly in the middle */
    char ready;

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
void clear_screen () {
    printf("\033[1;1H\033[2J");
}

//Asking player if they want to wash their hands, if the player does then the function is true.
int wash_hands () {
    char hands;
    while (1) {
        printf("Will you wash your hands today?\n");
        printf("Press \033[32my\033[m for \033[32myes!\033[m, Press \033[31mn\033[m for \033[31mno\033[m\n");
        scanf(" %c", &hands);

        if (hands == 'n') {
            return 0;
        }
        if (hands == 'y') {
            return 1;
        }
    }
}

void print_arena (char arena[10][20]) {
    int i, j, k = 0;
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 20; j++) {
            printf(" %c", arena[i][j]);
            k++;
            if (k % 20 == 0) {
                printf("\n");
            }
        }
    }
}