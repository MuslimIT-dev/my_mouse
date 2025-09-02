#include "my_mouse.h"

t_queue *create_queue() {
    t_queue *q = malloc(sizeof(t_queue));
    if (!q) return NULL;
    q->front = q->rear = NULL;
    return q;
}

void enqueue(t_queue *q, int row, int col) {
    t_q_node *newNode = malloc(sizeof(t_q_node));
    if (!newNode) return;
    newNode->point.row = row;
    newNode->point.col = col;
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

t_point dequeue(t_queue *q) {
    t_point p = {-1, -1};
    if (q->front == NULL) return p;
    t_q_node *temp = q->front;
    p = temp->point;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return p;
}

bool is_empty(t_queue *q) {
    return q->front == NULL;
}

void free_queue(t_queue *q) {
    while (!is_empty(q)) {
        dequeue(q);
    }
    free(q);
}