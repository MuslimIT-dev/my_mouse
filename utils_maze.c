#include "my_mouse.h"
#include <string.h>

#include "my_mouse.h"
#include <string.h>
#include <errno.h>
#include <limits.h>

bool parse_first_line(char *line, t_maze *maze) {
    if (!line || !maze) return false;

    size_t ln = strlen(line);
    if (ln > 0 && line[ln - 1] == '\n') {
        line[ln - 1] = '\0';
        ln--;
    }

    char *xpos = strchr(line, 'x');
    if (!xpos) return false;

    char *endptr = NULL;
    errno = 0;
    long rows = strtol(line, &endptr, 10);
    if (errno != 0 || endptr != xpos || rows <= 0 || rows > 1000) return false;

    errno = 0;
    long cols = strtol(xpos + 1, &endptr, 10);
    if (errno != 0 || cols <= 0 || cols > 1000) return false;

    if (!endptr) return false;

    size_t rem_len = strlen(endptr);
    if (rem_len != 5) return false;

    maze->rows = (int)rows;
    maze->cols = (int)cols;
    maze->full = endptr[0];
    maze->empty = endptr[1];
    maze->path = endptr[2];
    maze->entry = endptr[3];
    maze->exit_char = endptr[4];

    return true;
}

bool validate_and_load_grid(FILE *file, t_maze *maze) {
    maze->grid = calloc(maze->rows, sizeof(char *));
    if (!maze->grid) return false;

    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    int entry_count = 0;
    int exit_count = 0;

    for (int i = 0; i < maze->rows; i++) {
        read = getline(&line, &len, file);
        if (read == -1 || (int)strlen(line) != maze->cols + 1 || line[maze->cols] != '\n') {
             free(line);
             return false;
        }
        
        maze->grid[i] = malloc(sizeof(char) * (maze->cols + 1));
        if (!maze->grid[i]) {
            free(line);
            return false;
        }
        strncpy(maze->grid[i], line, maze->cols);
        maze->grid[i][maze->cols] = '\0';

        for (int j = 0; j < maze->cols; j++) {
            char c = maze->grid[i][j];
            if (c == maze->entry) {
                entry_count++;
                maze->start.row = i;
                maze->start.col = j;
            } else if (c == maze->exit_char) {
                exit_count++;
                maze->exit.row = i;
                maze->exit.col = j;
            } else if (c != maze->full && c != maze->empty) {
                free(line);
                return false;
            }
        }
    }
    free(line);
    return entry_count == 1 && exit_count == 1;
}

t_maze *load_maze(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) return NULL;

    char *line = NULL;
    size_t len = 0;
    if (getline(&line, &len, file) == -1) {
        fclose(file);
        free(line);
        return NULL;
    }

    t_maze *maze = calloc(1, sizeof(t_maze));
    if (!maze || !parse_first_line(line, maze)) {
        fclose(file);
        free(line);
        free(maze);
        return NULL;
    }
    free(line);

    if (!validate_and_load_grid(file, maze)) {
        fclose(file);
        free_maze(maze);
        return NULL;
    }

    fclose(file);
    return maze;
}

int solve(t_maze *maze) {
    t_point **parent = malloc(sizeof(t_point *) * maze->rows);
    if (!parent) return -1;
    for (int i = 0; i < maze->rows; i++) {
        parent[i] = malloc(sizeof(t_point) * maze->cols);
        if (!parent[i]) {
            for(int k = 0; k < i; k++) free(parent[k]);
            free(parent);
            return -1;
        }
        for (int j = 0; j < maze->cols; j++) {
            parent[i][j] = (t_point){-1, -1};
        }
    }

    t_queue *q = create_queue();
    enqueue(q, maze->start.row, maze->start.col);

    int dr[] = {-1, 0, 0, 1}; // Up, Left, Right, Down
    int dc[] = {0, -1, 1, 0};
    bool found = false;

    while (!is_empty(q) && !found) {
        t_point current = dequeue(q);

        for (int i = 0; i < 4; i++) {
            int next_row = current.row + dr[i];
            int next_col = current.col + dc[i];

            if (next_row >= 0 && next_row < maze->rows &&
                next_col >= 0 && next_col < maze->cols &&
                parent[next_row][next_col].row == -1)
            {
                if (next_row == maze->exit.row && next_col == maze->exit.col) {
                    parent[next_row][next_col] = current;
                    found = true;
                    break;
                }
                if (maze->grid[next_row][next_col] == maze->empty) {
                    parent[next_row][next_col] = current;
                    enqueue(q, next_row, next_col);
                }
            }
        }
    }

    int steps = 0;
    if (found) {
        t_point curr = maze->exit;
        while (parent[curr.row][curr.col].row != -1) {
            curr = parent[curr.row][curr.col];
            steps++;
            if (curr.row != maze->start.row || curr.col != maze->start.col) {
                maze->grid[curr.row][curr.col] = maze->path;
            }
        }
    } else {
        steps = -1;
    }

    free_queue(q);
    for (int i = 0; i < maze->rows; i++) {
        free(parent[i]);
    }
    free(parent);

    return steps;
}

void print_solved_maze(t_maze *maze) {
    printf("%dx%d%c%c%c%c%c\n", maze->rows, maze->cols, maze->full,
           maze->empty, maze->path, maze->entry, maze->exit_char);
    for (int i = 0; i < maze->rows; i++) {
        printf("%s\n", maze->grid[i]);
    }
}