
#include "BST.h"
#include <iostream>

void Initialize(Dict &dict) {
    dict = nullptr;
}

void Search(Register *reg, NodePtr &root) {
    if(root == nullptr) {
        printf("Error: Register %d not found\n", reg->Key);
        reg->Key = 0;
        return;
    }
    if(root->reg.Key > reg->Key){
        Search(reg, root->left);
        return;
    }
    if(root->reg.Key < reg->Key){
        Search(reg, root->right);
    } else {
        *reg = root->reg;
    }

}

void Insert(Register reg, NodePtr &root) {
    if(root == nullptr){
        root = (NodePtr) malloc(sizeof(Node));
        root->reg = reg;
        root->left = nullptr;
        root->right = nullptr;
        return;
    }
    if(reg.Key < root->reg.Key) {
        Insert(reg, root->left);
        return;
    }
    if(reg.Key > root->reg.Key){
        Insert(reg, root->right);
    } else {
        printf("Error: Register %d already exist!\n", reg.Key);
    }
}

namespace {
    void Predecessor(NodePtr &original, NodePtr &candidate) {
        if(candidate->right != nullptr){
            Predecessor(original, candidate->right);
            return;
        }
        original->reg = candidate->reg;
        original = candidate;
        candidate = candidate->left;
        free(original);
    }
}

void Remove(Register *reg, NodePtr &root) {
    NodePtr aux;
    if(root == nullptr) {
        printf("Error: Register %d doesn't exist in the Tree.\n", reg->Key);
        return;
    }
    if(reg->Key < root->reg.Key){
        Remove(reg, root->left);
        return;
    }
    if(reg->Key > root->reg.Key){
        Remove(reg, root->right);
        return;
    }
    if(root->right == nullptr){
        aux = root;
        root = root->left;
        free(aux);
        return;
    }
    if(root->left != nullptr){
        Predecessor(root, root->left);
        return;
    }
    aux = root;
    root = root->right;
    free(aux);
}

void PrintOrder(NodePtr root) {
    if(root != nullptr) {
        PrintOrder(root->left);
        printf("%d\n", root->reg.Key);
        PrintOrder(root->right);
    }
}

