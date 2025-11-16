#include "SortAlgorithms.h"
#include <iostream>

void PrintVector(ItemVector list) {
    printf("[");
    for(int i = 1; i <= NElements; i++){
        printf("%d", list[i].Key);
        if (i < NElements) printf(", ");
    }
    printf("]\n");
}

void SelectionSort(ItemVector list){
    Register aux;
    int min;
    for (int i = 1; i < NElements; i++){
        min = i;
        for (int j = i +1; j <= NElements; j++)
            if (list[j].Key < list[min].Key) min = j;
        if(min != i){
            aux = list[min];
            list[min] = list[i];
            list[i] = aux;
        }
    }
}

void InsertionSort(ItemVector list) {
    Register aux;
    int pos;
    for(int i = 2; i <= NElements; i++){
        aux = list[i];
        pos = i-1;
        list[0] = aux;
        while(list[pos].Key > aux.Key) {
            list[pos+1] = list[pos];
            pos--;
        }
        list[pos+1] = aux;
    }
}

void ShellSort(ItemVector list) {
    Register aux;
    int h = 1, pos;
    do {
        h = 3*h + 1;
    } while (h <= NElements);
    do {
        h /= 3;
        printf("h:%d\n", h);
        for(int i = h+1; i <= NElements; i++){
            aux = list[i];
            printf("pivot: %d\n", aux.Key);
            pos = i;
            while(list[pos-h].Key > aux.Key){
                printf("el_pos: %d - el_key: %d\n",pos-h, list[pos-h].Key);
                list[pos] = list[pos-h];
                pos -= h;
                if(pos<=h) break;
            }
            printf("saving pivot on pos %d\n", pos);
            list[pos] = aux;
        }
        printf("final list for h: %d\n", h);
        PrintVector(list);
    }while(h!=1);
}

// QuickSort Methods
namespace {
    // Adjust the relative positions related to the pivot, but doesn't make this the final positions.
    void PartitionHoare(ItemVector &list, int low, int high, int *i, int *j){
        Register mid, aux;
        *i = low;
        *j = high;
        mid = list[(*i + *j)/2];
        do {
            while (list[*i].Key < mid.Key) (*i)++;
            while (list[*j].Key > mid.Key) (*j)--;
            if (*i <= *j) {
                aux = list[*i];
                list[*i] = list[*j];
                list[*j] = aux;
                (*i)++;
                (*j)--;
            }
        } while (*i <= *j);
    }
    
    void QuickSortHoare(ItemVector &list, int low, int high) {
        int i, j;
        PartitionHoare(list, low, high, &i, &j);
        if (low < j) QuickSortHoare(list, low, j);
        if (i < high) QuickSortHoare(list, i, high);
    }
    
    // Put the pivot element in his final position.
    int PartitionLomuto(ItemVector &list, int low, int high) {
        Register aux;
        int pivot = list[high].Key;
        int i = low-1;
        for(int j = low; j <= high - 1; j++) {
            if(list[j].Key <= pivot) {
                i++;
                aux = list[i];
                list[i] = list[j];
                list[j] = aux;
            }
        }
    
        aux = list[i+1];
        list[i+1] = list[high];
        list[high] = aux;
    
        return (i+1);
    }
    
    void QuickSortLomuto(ItemVector &list, int low, int high) {
        if(low < high) {
            int i = PartitionLomuto(list, low, high);
            QuickSortLomuto(list, low, i-1);
            QuickSortLomuto(list, i+1, high);
        }
    }
}

void QuickSort(ItemVector &list) {
    // QuickSortHoare(list, 1, NElements);
    QuickSortLomuto(list, 1, NElements);
}

void Heapify(ItemVector &list, int low, int high) {
    Register aux;
    int i = low, j = 2*i;
    aux = list[i];
    while(j <= high) {
        if (j < high && list[j].Key < list[j+1].Key) j++;
        if (aux.Key >= list[j].Key) break;
        list[i] = list[j];
        i = j;
        j = 2*i;
    }
    list[i] = aux;
}

void HeapSort(ItemVector &list) {
    int low, high;
    Register aux;

    low = NElements/2 + 1;
    high = NElements;
    // Build Heap
    while(low > 1) {
        low--;
        Heapify(list, low, high);
    }

    // Order the vector
    while(high > 1) {
        aux = list[1];
        list[1] = list[high];
        list[high] = aux;
        high--;
        Heapify(list, low, high);
    }
}