#define KEY_SIZE 10
#define DICT_SIZE 10

typedef char TypeKey[KEY_SIZE+1];
typedef int Index;

typedef struct Node_str* NodePtr;

typedef struct {
    TypeKey Key;
} Register;

typedef struct Node_str {
    Register Item;
    NodePtr Next;
} Node;

typedef struct {
    NodePtr First;
    NodePtr Last;
} TypeList;

typedef TypeList Dict[DICT_SIZE];

void InitializeDict(Dict dict);
NodePtr Search(TypeKey key, Dict dict);
void Insert(Register reg, Dict dict);
void Remove(Register reg, Dict dict);