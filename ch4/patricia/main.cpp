#include <iostream>
#include "../common/Patricia.h"

using namespace std;

int main() {
    Dict dict;
    NodePtr newNode = nullptr;
    int key, h = 0;
    
    Initialize(dict);
    
    cin >> key;
    while(key != 0) {
        Insert(key, dict, newNode, 0, &h);
        cin >> key;
    }
    

    cin >> key;
    while(key != 0) {
        Search(key, dict);
        cin >> key;
    }

    return 0;
}