add_executable(EpidemicGame
        main.c
        enemies.c
        enemies.h
        goal.c
        goal.h
        EndScreen.c
        EndScreen.h
        colors.h
        Player.h
        Player_creation.c
        Player_movement.c
        arena.c
        arena.h
)
add_executable(enemies enemies.c enemies.h)
add_executable(EndScreen EndScreen.c EndScreen.h)
