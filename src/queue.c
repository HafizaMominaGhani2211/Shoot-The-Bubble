#include <stdlib.h>
#include <stddef.h>
#include "queue.h"

void queue_init(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
}

void queue_push(Queue *q, int row, int col) {
    QueueNode *node = (QueueNode *)malloc(sizeof(QueueNode));
    if (node == NULL) {
        return;
    }

    node->row = row;
    node->col = col;
    node->next = NULL;

    if (q->rear == NULL) {
        /* Queue was empty: the new node is both the front and rear. */
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}

int queue_pop(Queue *q, int *out_row, int *out_col) {
    if (q->front == NULL) {
        return 0; /* nothing to pop */
    }

    QueueNode *old_front = q->front;
    *out_row = old_front->row;
    *out_col = old_front->col;

    q->front = old_front->next;
    if (q->front == NULL) {
        /* We just removed the last node - rear must also become NULL. */
        q->rear = NULL;
    }

    free(old_front); /* give the memory back - we're done with this node */
    return 1;
}

/* ------------------------------------------------------------------
 * queue_is_empty
 * ------------------------------------------------------------------ */
int queue_is_empty(Queue *q) {
    return q->front == NULL;
}

void queue_destroy(Queue *q) {
    int r, c;
    while (queue_pop(q, &r, &c)) {
        /* looping until queue_pop returns 0 (empty) frees every node */
    }
}
