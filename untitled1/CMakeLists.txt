add_executable(EpidemicGame
        main.c
        enemies.c
        goal.c
        EndScreen.c    
        Player_creation.c
        Player_movement.c
        arena.c
        
)
add_executable(enemies enemies.c enemies.h)
add_executable(EndScreen EndScreen.c EndScreen.h)

add_library(arena arena.c)
add_library(Player_movement Player_movement.c)
add_library(Player_creation Player_creation.c)
add_library(Endscreen Endscreen.c)
add_library(goal goal.c)
add_library(enemies enemies.c)

target_link_libraries(arena Player_movement Player_creation Endscreen goal enemies main.c)
