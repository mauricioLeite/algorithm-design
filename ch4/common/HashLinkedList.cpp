#include "HashLinkedList.h"
#include <cstdlib>
#include <string.h>
#include <iostream>

namespace {
    void InitializeList(TypeList *list) {
        list->First = (NodePtr) malloc(sizeof(Node));
        list->Last = list->First;
        list->First->Next = nullptr;
    }

    int IsListEmpty(TypeList list) {
        return (list.First == list.Last);
    }

    void InsertItem(Register item, TypeList *list) {
        list->Last->Next = (NodePtr) malloc(sizeof(Node));
        list->Last = list->Last->Next;
        list->Last->Item = item;
        list->Last->Next = nullptr;
    }

    void RemoveItem(NodePtr p, TypeList *list, Register *item) {
        NodePtr q;
        
        if (IsListEmpty(*list) || p == nullptr || p->Next == nullptr) {
            printf("Error: Cannot remove item. Empty list or item don't exists.\n");
            return;
        }

        q = p->Next;
        *item = q->Item;
        p->Next = q->Next;

        if (p->Next == nullptr) {
            list->Last = p;
        }

        free(q);
    }
}

Index h(TypeKey key) {
    int sum = 0;
    for(int i = 0; i < KEY_SIZE && key[i] != '\0'; i++) {
        sum += key[i];
    }
    return sum % DICT_SIZE;
}

void InitializeDict(Dict dict) {
    for (int i = 0; i < DICT_SIZE; i++) {
        InitializeList(&dict[i]);
    }
}

NodePtr Search(TypeKey key, Dict dict) {
    int i = h(key);
    if(IsListEmpty(dict[i])) {
        return nullptr;
    }
    else {
        NodePtr aux = dict[i].First;
        while(aux->Next != nullptr && strcmp(key, aux->Next->Item.Key) != 0) aux = aux->Next;
        if(aux->Next != nullptr && strcmp(key, aux->Next->Item.Key) == 0) {
            return aux;
        }
        else {
            return nullptr;
        }
    }
}

void Insert(Register reg, Dict dict) {
    if(Search(reg.Key, dict) == nullptr) {
        int i = h(reg.Key);
        InsertItem(reg, &dict[i]);
    }
    else {
        printf("Error: Key %s already exists in the dictionary.\n", reg.Key);
    }
}
void Remove(Register reg, Dict dict) {
    NodePtr aux  = Search(reg.Key, dict);
    if(aux == nullptr) {
        printf("Error: Key %s not found in the dictionary.\n", reg.Key);
    }
    else {
        int i = h(reg.Key);
        RemoveItem(aux, &dict[i], &reg);
    }
}