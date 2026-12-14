//
// Created by Frede on 27-11-2026.
//
#ifndef UNTITLED_ENEMIES_H
#define UNTITLED_ENEMIES_H
#include <bemapiset.h>
#include <stdbool.h>
#include "Player.h"


#define number_of_obstacles 11

typedef struct {
    char obstacle_name;
    int column_x;
    int row_y;
    bool infected;
    bool recovered;
    int transmission_radius;

    DWORD infection_timestamp; //Usinged long (DWORD) timestamps from <bemapiset.h>
    DWORD exposure_timestamp;

} Obstacle;

//global variable
extern int INFECTED_COUNT;

//prototypes
void create_obstacle(Obstacle obstacles[]);

void infection_status(Player current_player, Obstacle obstacles[]);

void infection_status_obstacle( Obstacle obstacles[]);

void update_infection_time(Obstacle obstacles[]);

int count_infected(Obstacle obstacles[]);

#endif //UNTITLED_ENEMIES_H
