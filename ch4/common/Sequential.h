#define NMAX 1000

typedef int TypeKey;

typedef struct {
    TypeKey Key;
} Register;

typedef int Index;

typedef struct {
    Register Item[NMAX+1];
    Index size;
} Dict;

void InitializeDict(Dict *dict);
Index SequentialSearch(TypeKey key, Dict *dict);
void Insert(Register reg, Dict *dict);
void PrintDict(Dict *dict);
