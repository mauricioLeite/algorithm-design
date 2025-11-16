#define NMAX 1000

typedef int TypeKey;

typedef struct {
    TypeKey Key;
} Register;

typedef struct Node_str* NodePtr;

typedef enum { Vertical, Horizontal } Inclination;

typedef struct Node_str {
    Register reg;
    NodePtr left;
    NodePtr right;
    Inclination BLeft, BRight;
} Node;

typedef NodePtr Dict;

void Initialize(Dict &dict);
void Search(Register *reg, NodePtr &root);
void Insert(Register reg, NodePtr &root);
void Remove(Register *reg, NodePtr &root);
void PrintOrder(NodePtr root);
