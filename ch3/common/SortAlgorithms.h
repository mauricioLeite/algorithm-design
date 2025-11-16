#define NElements 10

typedef int TypeKey;

typedef struct {
    TypeKey Key;
} Register;

// First position is a sentinel
typedef Register ItemVector[NElements+1];

void PrintVector(ItemVector list);
void SelectionSort(ItemVector list);
void InsertionSort(ItemVector list);
void ShellSort(ItemVector list);
void QuickSort(ItemVector &list);
void HeapSort(ItemVector &list);