
#include "SBB.h"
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
        return;
    } else {
        *reg = root->reg;
    }

}

namespace {
    void LL(NodePtr &root) {
        NodePtr aux = root->left;
        root->left = aux->right;
        aux->right = root;
        aux->BLeft = Vertical;
        root->BLeft = Vertical;
        root = aux;
    }

    void LR(NodePtr &root) {
        NodePtr aux, aux2;
        aux = root->left;
        aux2 = aux->right;
        aux->BRight = Vertical;
        root->BLeft = Vertical;
        aux->right = aux2->left;
        aux2->left = aux;
        root->left = aux2->right;
        aux2->right = root;
        root = aux2;
    }

    void RR(NodePtr &root){
        NodePtr aux;
        aux = root->right;
        root->right = aux->left;
        aux->left = root;
        aux->BRight = Vertical;
        root->BRight = Vertical;
        root = aux;
    }

    void RL(NodePtr &root){
        NodePtr aux, aux2;
        aux = root->right;
        aux2 = aux->left;
        aux->BLeft = Vertical;
        root->BRight = Vertical;
        aux->left = aux2->right;
        aux2->right = aux;
        root->right = aux2->left;
        aux2->left = root;
        root = aux2;
    }

    void InsertBalanced(Register reg, NodePtr &root, Inclination *inclination, int *end){
        if(root == nullptr) {
            root = (NodePtr) malloc(sizeof(Node));
            *inclination = Horizontal;
            root->reg = reg;
            root->BLeft = Vertical;
            root->BRight = Vertical;
            root->left = nullptr;
            root->right = nullptr;
            *end = 0;
            return;
        }
        if(reg.Key == root->reg.Key){
            *end = 1;
            printf("Error: Register %d already exist!\n", reg.Key);
            return;
        }
        if(reg.Key < root->reg.Key) {
            InsertBalanced(reg, root->left, &root->BLeft, end);
            if(*end)    return;
            if(root->BLeft != Horizontal) {
                *end = 1;
                return;
            }
            if(root->left->BLeft == Horizontal) {
                LL(root);
                *inclination = Horizontal;
                return;
            }
            if(root->left->BRight == Horizontal) {
                LR(root);
                *inclination = Horizontal;
                return;
            }
        }
        else {
            InsertBalanced(reg, root->right, &root->BRight, end);
            if(*end)    return;
            if(root->BRight != Horizontal) {
                *end = 1;
                return; 
            }
            if(root->right->BRight == Horizontal) {
                RR(root);
                *inclination = Horizontal;
                return;
            }
            if(root->right->BLeft == Horizontal) {
                RL(root);
                *inclination = Horizontal;
                return;
            }
        }
    }

}

void Insert(Register reg, NodePtr &root) {
    int end;
    Inclination inclination;
    InsertBalanced(reg, root, &inclination, &end);
}

namespace {
    void LeftShort(NodePtr &root, int *end) {
        NodePtr aux;
        if(root->BLeft == Horizontal) {
            root->BLeft = Vertical;
            *end = 1;
            return;
        }
        if(root->BRight == Horizontal) {
            aux = root->right;
            root->right = aux->left;
            aux->left = root;
            root = aux;
            if(root->left != nullptr && root->left->right != nullptr) {
                if(root->left->right->BLeft == Horizontal) {
                    RL(root->left);
                    root->BLeft = Vertical;
                }
                else if(root->left->right->BRight == Horizontal) {
                    RL(root->left);
                    root->BLeft = Vertical;
                }
            }
            *end = 1;
            return;
        }
        root->BRight = Horizontal;
        if(root->right->BLeft == Horizontal) {
            RL(root);
            *end = 1;
            return;
        }
        if(root->right->BRight == Horizontal) {
            RR(root);
            *end = 1;
        }
    }

    void RightShort(NodePtr &root, int *end) {
        NodePtr aux;
        if(root->BRight == Horizontal) {
            root->BRight = Vertical;
            *end = 1;
            return;
        }
        if(root->BLeft == Horizontal) {
            aux = root->left;
            root->left = aux->right;
            aux->right = root;
            root = aux;
            if(root->right != nullptr && root->right->left != nullptr) {
                if(root->right->left->BRight == Horizontal) {
                    LR(root->right);
                    root->BRight = Vertical;
                } 
                else if(root->right->left->BLeft == Horizontal) {
                    LL(root->right);
                    root->BRight = Vertical;
                }
            }
            *end = 1;
            return;
        }
        root->BLeft = Horizontal;
        if(root->left->BRight == Horizontal) {
            LR(root);
            *end = 1;
            return;
        }
        if(root->left->BLeft == Horizontal) {
            LL(root);
            *end = 1;
        }
    }

    void Predecessor(NodePtr &original, NodePtr &candidate, int *end) {
        if(candidate->right != nullptr){
            Predecessor(original, candidate->right, end);
            if(*end) RightShort(candidate, end);
            return;
        }

        original->reg = candidate->reg;
        original = candidate;
        candidate = candidate->left;
        free(original);

        if(candidate != nullptr) *end = 1;
    }

    void RemoveBalanced(Register reg, NodePtr &root, int *end) {
        NodePtr aux;
        if(root == nullptr) {
            printf("Error: Register %d doesn't exist in the Tree.\n", reg.Key);
            *end = 1;
            return;
        }
        if(reg.Key < root->reg.Key){
            RemoveBalanced(reg, root->left, end);
            if(!*end) LeftShort(root, end);
            return;
        }
        if(reg.Key > root->reg.Key){
            RemoveBalanced(reg, root->right, end);
            if(!*end) RightShort(root, end);
            return;
        }
        *end = 0;
        aux = root;
        if(aux->right == nullptr){
            root = aux->left;
            if(root != nullptr) *end = 1;
            return;
        }
        if(aux->left == nullptr){ 
            root = aux->right;
            if(root != nullptr) *end = 1;
            return;
        }
        Predecessor(root, root->left, end);
        if(!*end) LeftShort(root, end);
    }
}

void Remove(Register *reg, NodePtr &root) {
    int end;
    RemoveBalanced(*reg, root, &end);
}

void PrintOrder(NodePtr root) {
    if(root != nullptr) {
        PrintOrder(root->left);
        printf("%d\n", root->reg.Key);
        PrintOrder(root->right);
    }
}

