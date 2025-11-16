#include <iostream>
#include "common/SortAlgorithms.h"

using namespace std;

int main() {
    ItemVector list;
    Register item;

    for(int i = 1; i <= NElements; i++){
        cin >> item.Key;
        list[i] = item;
    }

    PrintVector(list);
    // SelectionSort(list);
    // InsertionSort(list);
    // ShellSort(list);
    // QuickSort(list);
    HeapSort(list);

    PrintVector(list);

    return 0;
}