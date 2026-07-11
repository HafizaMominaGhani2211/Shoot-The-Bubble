#ifndef QUEUE_H
#define QUEUE_H

typedef struct QueueNode {
    int row, col;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
} Queue;

void queue_init(Queue *q);
void queue_push(Queue *q, int row, int col);
int  queue_pop(Queue *q, int *out_row, int *out_col); /* returns 0 if empty */
int  queue_is_empty(Queue *q);
void queue_destroy(Queue *q);

#endif /* QUEUE_H */
