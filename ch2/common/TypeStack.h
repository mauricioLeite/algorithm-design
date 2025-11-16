typedef struct Node_str* NodePtr;

typedef char TypeKey;

typedef struct {
    TypeKey Key;
} Register;

typedef struct Node_str {
    Register Item;
    NodePtr Next;
} StackNode;

typedef struct {
    NodePtr Top;
    NodePtr Bottom;
    int Size;
} TypeStack;

void InitializeStack(TypeStack *stack);
int IsStackEmpty(TypeStack stack);
void Push(Register item, TypeStack *stack);
void Pop(TypeStack *stack, Register *item);
int StackSize(TypeStack stack);