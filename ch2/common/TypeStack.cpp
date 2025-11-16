#include "TypeStack.h"
#include <cstdlib>
#include <iostream>

void InitializeStack(TypeStack *stack) {
    stack->Top = (NodePtr) malloc(sizeof(StackNode));
    stack->Bottom = stack->Top;
    stack->Top->Next = nullptr;
    stack->Size = 0;
}

int IsStackEmpty(TypeStack stack) {
    return (stack.Top == stack.Bottom);
}

void Push(Register item, TypeStack *stack) {
    NodePtr newNode = (NodePtr) malloc(sizeof(StackNode));
    stack->Top->Item = item;
    newNode->Next = stack->Top;
    stack->Top = newNode;
    stack->Size++;
}

void Pop(TypeStack *stack, Register *item) {
    NodePtr tempNode;

    if (IsStackEmpty(*stack)) {
        printf("Error: Cannot pop item. Stack is empty.\n");
        return;
    }
    tempNode = stack->Top;
    stack->Top = tempNode->Next;
    *item = tempNode->Next->Item;
    free(tempNode);
    stack->Size--;
}

int StackSize(TypeStack stack) {
    return stack.Size;
}