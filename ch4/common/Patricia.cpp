
#include "Patricia.h"
#include <iostream>

void Initialize(Dict &dict) {
    dict = (NodePtr) malloc(sizeof(Node));
    dict->node.internal.index = 0;
    dict->node.internal.left = nullptr;
}


bool Bit(IndexBit i, TypeKey key){
    return ((key >> (i-1)) & 1);
}

int CheckExternal(NodePtr node) {
    return (node->type == External);
}

void CreateNodes(TypeKey key,  TypeKey ka, int i, NodePtr &root, int *h) {
    NodePtr aux, aux2;
    int b = 1;
    while(b && i<=D){ 
        if(Bit(i, key) == Bit(i, ka)) {
            i++;
        } else {
            b = 0;
        }
    }
    if(i > D) {
        *h = 1;
        return;
    }
    *h = 0;
    aux = (NodePtr) malloc(sizeof(Node));
    aux2 = (NodePtr) malloc(sizeof(Node));
    aux->type = Internal;
    aux->node.internal.index = i;
    if(Bit(i, key) == 0) aux->node.internal.left = aux2;
    else aux->node.internal.right = aux2;
    aux2->type = External;
    aux2->node.key = key;
    root = aux;
}

void Search(TypeKey key, NodePtr root) {
    if(CheckExternal(root)) {
        if(root->node.key == key) {
            printf("Key %d found\n", key);
        } else {
            printf("Error: Key %d not found\n", key);
        }
        return;
    }
    if(Bit(root->node.internal.index, key) == 0) {
        Search(key, root->node.internal.left);
    } else {
        Search(key, root->node.internal.right);
    }
}


void Insert(TypeKey key, NodePtr &root, NodePtr &newNode, int i, int *h) {
    if(root == nullptr) {
        *h = 1;
        root = (NodePtr) malloc(sizeof(Node));
        root->type = External;
        root->node.key = key;
        return;
    }
    if(CheckExternal(root)){
        CreateNodes(key, root->node.key, i+1, newNode, h);
        return;
    }
    if(root->node.internal.index == i+1) i++;
    if(Bit(root->node.internal.index, key) == 0) {
        Insert(key, root->node.internal.left, newNode, i, h);
        if(*h) return;
        if(root->node.internal.index >= newNode->node.internal.index) return;
        *h = 1;
        if(Bit(newNode->node.internal.index, key) == 0) {
            newNode->node.internal.right = root->node.internal.left;
        } else {
            newNode->node.internal.left = root->node.internal.left;
        }
        root->node.internal.left = newNode;
        return;
    }
    Insert(key, root->node.internal.right, newNode, i, h);
    if(*h) return;
    if(root->node.internal.index >= newNode->node.internal.index) return;
    *h = 1;
    if(Bit(newNode->node.internal.index, key) == 0) {
        newNode->node.internal.right = root->node.internal.right;
    } else {
        newNode->node.internal.left = root->node.internal.right;
    }
    root->node.internal.right = newNode;
}
