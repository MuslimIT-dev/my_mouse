#ifndef MY_MOUSE_H
#define MY_MOUSE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int row;
    int col;
} t_point;

typedef struct s_q_node {
    t_point point;
    struct s_q_node *next;
} t_q_node;

typedef struct {
    t_q_node *front;
    t_q_node *rear;
} t_queue;

typedef struct {
    int rows;
    int cols;
    char full;
    char empty;
    char path;
    char entry;
    char exit_char;
    char **grid;
    t_point start;
    t_point exit;
} t_maze;

// my_mouse.c
int my_mouse(int argc, char **argv);

// helpers.c
void free_grid(char **grid, int rows);
void free_maze(t_maze *maze);
void print_map_error();

// utils_queue.c
t_queue *create_queue();
void enqueue(t_queue *q, int row, int col);
t_point dequeue(t_queue *q);
bool is_empty(t_queue *q);
void free_queue(t_queue *q);

// utils_maze.c
bool parse_first_line(char *line, t_maze *maze);
bool validate_and_load_grid(FILE *file, t_maze *maze);
t_maze *load_maze(const char *filename);
int solve(t_maze *maze);
void print_solved_maze(t_maze *maze);

#endif