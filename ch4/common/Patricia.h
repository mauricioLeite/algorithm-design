#define D 10

typedef int TypeKey;

typedef int IndexBit;

typedef enum { Internal, External } NodeType;

typedef struct Node_str* NodePtr;

typedef struct Node_str {
    NodeType type;
    union {
        struct {
            IndexBit index;
            NodePtr left;
            NodePtr right;
        } internal;
        TypeKey key;
    } node;
} Node;

typedef NodePtr Dict;

void Initialize(Dict &dict);
bool Bit(IndexBit i, TypeKey key);
int CheckExternal(NodePtr node);
void CreateNodes(TypeKey key,  TypeKey ka, int i, NodePtr &root, int *h);
void Search(TypeKey key, NodePtr root);
void Insert(TypeKey key, NodePtr &root, NodePtr &newNode, int i, int *h);