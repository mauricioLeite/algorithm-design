#include "../common/TypeStack.h"
#include <iostream>

using namespace std;

#define MaxStackSize 70
#define CancelChar '#'
#define CancelLine '\\'
#define NewLineChar '@'
#define MarkEOF '~'

void PrintStack(TypeStack *stack){
    Register item;
    TypeStack tempStack;
    InitializeStack(&tempStack);

    while(!IsStackEmpty(*stack)){
        Pop(stack, &item);
        Push(item, &tempStack);
    }

    while(!IsStackEmpty(tempStack)){
        Pop(&tempStack, &item);
        cout << item.Key;
    }
    cout << endl;
}

int main(){
    TypeStack textStack;
    Register item;

    InitializeStack(&textStack);
    scanf("%c", &item.Key);
    if(item.Key == '\n') item.Key = ' ';
    while (item.Key != MarkEOF){
        if (item.Key == CancelChar){
            Pop(&textStack, &item);
        }
        else if (item.Key == CancelLine){
            while(!IsStackEmpty(textStack)){
                Pop(&textStack, &item);
            }
        }
        else if (item.Key == NewLineChar){
            PrintStack(&textStack);
        } else {
            if(StackSize(textStack)  == MaxStackSize) PrintStack(&textStack);
            Push(item, &textStack);           
        }
        scanf("%c", &item.Key);
        if(item.Key == '\n') item.Key = ' ';
    }

    if(!IsStackEmpty(textStack)) PrintStack(&textStack);
    return 0;
}


