#include "Binary.h"
#include <iostream>

using namespace std;

void InitializeDict(Dict *dict) {
    dict->size = 0;
}

Index BinarySearch(TypeKey key, Dict *dict) {
    int i, low, high;
    low = 1;
    high = dict->size;
    do {
        i = (low+high)/2;
        if(key > dict->Item[i].Key) low = i+1;
        else high = i-1;
    } while(key != dict->Item[i].Key && low <= high);
    if(key == dict->Item[i].Key) return i;
    else return 0;
}

namespace {
    void Partition(Dict *dict, int low, int high, int *i, int *j) {
        Register mid, aux;
        *i = low;
        *j = high;
        mid = dict->Item[(*i + *j)/2];
        do {
            while(dict->Item[*i].Key < mid.Key) (*i)++;
            while(dict->Item[*j].Key > mid.Key) (*j)--;
            if(*i <= *j) {
                aux = dict->Item[*i];
                dict->Item[*i] = dict->Item[*j];
                dict->Item[*j] = aux;
                (*i)++;
                (*j)--;
            }
        } while (*i <= *j);
    }

    void QuickSort(Dict *dict, int low, int high){
        int i, j;
        Partition(dict, low, high, &i, &j);
        if(low < j) QuickSort(dict, low, j);
        if(i < high) QuickSort(dict, i, high);
    }
}

void Insert(Register reg, Dict *dict) {
    if(dict->size == NMAX) printf("Error: Dictionary is full.\n");
    else {
        dict->size++;
        dict->Item[dict->size] = reg;
        QuickSort(dict, 1, dict->size);
    }
}

void PrintDict(Dict *dict) {
    printf("Dictionary length: %d\nKeys: [", dict->size);
    for(int i = 1; i <= dict->size; i++) {
        printf("%d", dict->Item[i].Key);
        if(i < dict->size) printf(", ");
    }
    printf("]\n");
}