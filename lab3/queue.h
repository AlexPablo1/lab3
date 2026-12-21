typedef struct QueueNode {
    int data;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode* head;
    QueueNode* tail;
} Queue;

int queue_push(Queue* q, int value);
int queue_pop(Queue* q, int* value);
int queue_copy(Queue* dst, Queue* src);