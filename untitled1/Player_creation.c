#include <stdio.h>

#include "arena.h"
#include "Player.h"


//1. Player start-position, ask group next time
//2. Player symbol displayed by "P"
//3. Transmitting radius towards NPC's


//example on current_player creation, starts in the top left corner of map, displayed by P, transmission radius 3
//implement radius d, instead of 3
Player create_player(void) {

    Player current_player = {'P', 0, 0, transmission_radius_adjustment()}; //tells current position of player

    return current_player;
}

// adjusts the transmission radius depending on whether the user washed their hands or not (Olha, you can use this in the distance calculator)
int transmission_radius_adjustment() {
    int radius = 3; // default radius

    if (washed_hands == 'y') {
        radius = 1; // shirnk radius
        return radius;
    }
    if (washed_hands == 'n') {
        return radius; // maintian original size
    }
}
