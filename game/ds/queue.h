/*
 * ds/queue.h  -  linked-list queue (FIFO) that holds the level plan
 * Owner: Md Asif
 */
#ifndef DS_QUEUE_H
#define DS_QUEUE_H

// =============================================================
//  3. QUEUE  (the level plan)  First In, First Out
// =============================================================
struct QueueNode {
    Event data;
    QueueNode* next;
};

struct EventQueue {
    QueueNode* front;
    QueueNode* rear;
    int size;
};

void initQueue(EventQueue& q) {
    q.front = NULL;
    q.rear = NULL;
    q.size = 0;
}

bool isQueueEmpty(EventQueue& q) {
    return q.front == NULL;
}

void enqueue(EventQueue& q, Event e) {          // add at the REAR
    QueueNode* newNode = new QueueNode;
    newNode->data = e;
    newNode->next = NULL;
    if (q.rear == NULL) {                       // queue was empty
        q.front = newNode;
        q.rear = newNode;
    } else {
        q.rear->next = newNode;
        q.rear = newNode;
    }
    q.size++;
}

Event dequeue(EventQueue& q) {                  // remove from the FRONT
    QueueNode* temp = q.front;
    Event e = temp->data;
    q.front = q.front->next;
    if (q.front == NULL) q.rear = NULL;         // queue became empty
    delete temp;
    q.size--;
    return e;
}

void clearQueue(EventQueue& q) {
    while (!isQueueEmpty(q))
        dequeue(q);
}

#endif
