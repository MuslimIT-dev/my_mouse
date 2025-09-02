#include "my_mouse.h"

void free_grid(char **grid, int rows) {
    if (!grid) return;
    for (int i = 0; i < rows; i++) {
        free(grid[i]);
    }
    free(grid);
}

void free_maze(t_maze *maze) {
    if (!maze) return;
    free_grid(maze->grid, maze->rows);
    free(maze);
}

void print_map_error() {
    fprintf(stderr, "MAP ERROR");
}