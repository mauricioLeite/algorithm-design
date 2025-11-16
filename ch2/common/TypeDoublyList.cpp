#include "TypeDoublyList.h"
#include <cstdlib>
#include <iostream>

void InitializeList(TypeDoublyList *list) {
    list->First = (NodePtr) malloc(sizeof(Node));
    list->Last = list->First;
    list->First->Prev = list->Last;
    list->Last->Next = list->First;
}

int IsListEmpty(TypeDoublyList list) {
    return (list.First == list.Last);
}

void InsertItem(Register item, TypeDoublyList *list) {
    NodePtr q = (NodePtr) malloc(sizeof(Node));
    q->Item = item;
    q->Next = list->Last->Next;
    q->Prev = list->Last;
    list->Last->Next = q;
    q->Next->Prev = q;
    list->Last = q;
}

void RemoveItem(NodePtr p, TypeDoublyList *list, Register *item) {
    NodePtr q;
    
    if (IsListEmpty(*list) || p == nullptr) {
        printf("Error: Cannot remove item. Empty list or item don't exists.\n");
        return;
    }

    q = p->Next;
    *item = q->Item;
    p->Next = q->Next;
    q->Next->Prev = p;

    if (p->Next == list->First) {
        list->Last = p;
    }

    free(q);
}

void PrintList(TypeDoublyList list) {
    NodePtr p = list.First->Next;
    printf("Forward traversal: [ ");
    while (p != list.First) {
        printf("%d", p->Item.Key);
        p = p->Next;
        if(p != list.First) printf(", ");
    }
    printf("]\n");

    p = list.Last;
    printf("Backward traversal: [ ");
    while (p != list.First) {
        printf("%d", p->Item.Key);
        p = p->Prev;
        if(p != list.First) printf(", ");
    }
    printf("]\n");
}