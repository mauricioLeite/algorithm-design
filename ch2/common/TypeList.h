#define NOptions 3
#define NCourses 7

typedef struct Node_str* NodePtr;

typedef int TypeKey;

typedef struct {
    TypeKey Key;
    int FinalGrade;
    int Options[NOptions];
} Register;

typedef struct Node_str {
    Register Item;
    NodePtr Next;
} Node;

typedef struct {
    NodePtr First;
    NodePtr Last;
} TypeList;

void InitializeList(TypeList *list);
int IsListEmpty(TypeList list);
void InsertItem(Register item, TypeList *list);
void RemoveItem(NodePtr p, TypeList *list, Register *item);
void PrintList(TypeList list);