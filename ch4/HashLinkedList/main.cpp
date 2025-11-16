#include <iostream>
#include <cstring>
#include "../common/HashLinkedList.h"

using namespace std;

int main() {
    Dict dict;
    Register item;
    NodePtr aux;
    TypeKey key;

    InitializeDict(dict);

    printf("Insertion phase:\n");
    cin >> item.Key;
    while(strcmp(item.Key, "-exit") != 0) {
        Insert(item, dict);
        cout << "Processed item: " << item.Key << endl;
        cin >> item.Key;
    }

    printf("\nSearch phase:\n");
    cin >> key;
    while(strcmp(key, "-exit") != 0) {
        aux = Search(key, dict);
        if(aux != nullptr) printf("Key %s found\n", aux->Next->Item.Key);
        else printf("Key %s not found\n", key);
        cin >> key;
    }

    printf("\nRemoval phase:\n");
    cin >> item.Key;
    while(strcmp(item.Key, "-exit") != 0) {
        Remove(item, dict);
        cout << "Processed item: " << item.Key << endl;
        cin >>item. Key;
    }

    printf("\nFinal search phase:\n");
    cin >> key;
    while(strcmp(key, "-exit") != 0) {
        aux = Search(key, dict);
        if(aux != nullptr) printf("Key %s found\n", aux->Next->Item.Key);
        else printf("Key %s not found\n", key);
        cin >> key;
    }

    return 0;
}