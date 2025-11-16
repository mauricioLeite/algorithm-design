typedef struct Node_str* NodePtr;

typedef int TypeKey;

typedef struct {
    TypeKey Key;
} Register;

typedef struct Node_str {
    Register Item;
    NodePtr Next;
    NodePtr Prev;
} Node;

typedef struct {
    NodePtr First;
    NodePtr Last;
} TypeDoublyList;

void InitializeList(TypeDoublyList *list);
int IsListEmpty(TypeDoublyList list);
void InsertItem(Register item, TypeDoublyList *list);
void RemoveItem(NodePtr p, TypeDoublyList *list, Register *item);
void PrintList(TypeDoublyList list);