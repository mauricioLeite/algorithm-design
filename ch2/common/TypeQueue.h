typedef struct Node_str* NodePtr;

typedef int TypeKey;

typedef struct {
    TypeKey Key;
} Register;

typedef struct Node_str {
    Register Item;
    NodePtr Next;
} QueueNode;

typedef struct {
    NodePtr Front;
    NodePtr Back;
    int Size;
} TypeQueue;

void InitializeQueue(TypeQueue *queue);
int IsQueueEmpty(TypeQueue queue);
void Push(Register item, TypeQueue *queue);
void Pop(TypeQueue *queue, Register *item);
int QueueSize(TypeQueue queue);