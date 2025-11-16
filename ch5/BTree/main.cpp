#include <iostream>
#include "../common/BTree.h"

using namespace std;

int main() {
    Dict dict;
    Register item;
    int key;

    Initialize(dict);

    printf("Insertion phase:\n");
    cin >> item.key;
    while(item.key != 0) {
        Insert(item, dict);
        printf("\nB-Tree after insertion of %d:\n", item.key);
        PrintDict(dict);
        cin >> item.key;
    }

    printf("\nB-Tree structure after insertions:\n");
    PrintDict(dict);

    printf("\nSearch phase:\n");
    cin >> item.key;
    while(item.key != 0) {
        Search(&item, dict);
        if(item.key != 0) printf("Key %d found\n", item.key);
        cin >>item.key;
    }

    printf("\nRemoval phase:\n");
    cin >> key;
    while(key != 0) {
        Remove(key, dict);
        printf("\nB-Tree after removal of %d:\n", key);
        PrintDict(dict);
        cin >>key;
    }

    PrintDict(dict);

    printf("\nFinal search phase:\n");
    cin >> item.key;
    while(item.key != 0) {
        Search(&item, dict);
        if(item.key != 0) printf("Key %d found\n", item.key);
        cin >>item.key;
    }

    return 0;
}