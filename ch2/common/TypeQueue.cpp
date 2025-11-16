#include "TypeQueue.h"
#include <cstdlib>
#include <iostream>

void InitializeQueue(TypeQueue *queue) {
    queue->Front = (NodePtr) malloc(sizeof(QueueNode));
    queue->Back = queue->Front;
    queue->Front->Next = nullptr;
    queue->Size = 0;
}

int IsQueueEmpty(TypeQueue queue) {
    return (queue.Front == queue.Back);
}

void Push(Register item, TypeQueue *queue) {
    queue->Back->Next = (NodePtr) malloc(sizeof(QueueNode));
    queue->Back = queue->Back->Next;
    queue->Back->Item = item;
    queue->Back->Next = nullptr;
    queue->Size++;
}

void Pop(TypeQueue *queue, Register *item) {
    NodePtr q; 
    if(IsQueueEmpty(*queue)) {
        printf("Error: Attempt to pop from an empty queue.\n");
        return;
    }
    q = queue->Front;
    queue->Front = queue->Front->Next;
    *item = queue->Front->Item;
    free(q);
    queue->Size--;
}

int QueueSize(TypeQueue queue) {
    return queue.Size;
}