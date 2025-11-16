#include "Sequential.h"
#include <iostream>

using namespace std;

void InitializeDict(Dict *table) {
    table->size = 0;
}

Index SequentialSearch(TypeKey key, Dict *dict) {
    int i;
    dict->Item[0].Key = key;
    i = dict->size + 1;
    do {
        i--;
    } while(dict->Item[i].Key != key);
    return i;
}

void Insert(Register reg, Dict *dict) {
    if(dict->size == NMAX) printf("Error: Dictionary is full.\n");
    else {
        dict->size++;
        dict->Item[dict->size] = reg;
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