#define MIN_REGS 1
#define MAX_REGS MIN_REGS*2

typedef int TypeKey;

typedef struct {
    TypeKey key;
} Register;

typedef struct Page_str* PagePtr;

typedef struct Page_str {
    int n;
    Register registers[MAX_REGS];
    PagePtr pages[MAX_REGS + 1];
} Page;

typedef PagePtr Dict;

void Initialize(Dict &dict);
void Search(Register* reg, Dict &dict);
void Insert(Register reg, Dict &dict);
void Remove(TypeKey key, Dict &dict);
void PrintDict(Dict &dict);