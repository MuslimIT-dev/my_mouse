#include "my_mouse.h"

int my_mouse(int argc, char **argv) {
    if (argc != 2) {
        return 1;
    }

    t_maze *maze = load_maze(argv[1]);
    if (!maze) {
        print_map_error();
        return 1;
    }

    int steps = solve(maze);
    if (steps == -1) {
        print_map_error();
        free_maze(maze);
        return 1;
    }

    print_solved_maze(maze);
    printf("%d STEPS!\n", steps);

    free_maze(maze);
    return 0;
}