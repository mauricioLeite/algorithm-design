#include "TypeList.h"
#include <cstdlib>
#include <iostream>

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

void PrintList(TypeList list) {
    NodePtr p = list.First->Next;
    while (p != nullptr) {
        printf("Key: %d\n", p->Item.Key);
        p = p->Next;
    }
}