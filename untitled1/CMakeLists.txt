add_executable(EpidemicGame
        main.c
        enemies.c
        enemies.h
        goal.c
        goal.h
        EndScreen.c
        EndScreen.h
        colors.h
        arena.c
        arena.h
        Player_movement.c
        Player_creation.c
        Player.h
)
add_executable(enemies enemies.c enemies.h)
add_executable(EndScreen EndScreen.c EndScreen.h)
