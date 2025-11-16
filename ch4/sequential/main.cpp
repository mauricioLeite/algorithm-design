#include <iostream>
#include "../common/Sequential.h"

using namespace std;

int main() {
    Dict dict;
    Register item;
    int key, index;

    InitializeDict(&dict);

    cin >> item.Key;
    while(item.Key != 0) {
        Insert(item, &dict);
        cin >> item.Key;
    }

    PrintDict(&dict);
    
    cin >> key;
    while(key != 0) {
        index = SequentialSearch(key, &dict);
        if(index > 0) printf("Key %d found at index %d\n", key, index);
        else printf("Key %d not found.\n", key);
        cin >> key;
    }

    return 0;
}