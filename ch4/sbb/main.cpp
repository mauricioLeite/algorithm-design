#include <iostream>
#include "../common/SBB.h"

using namespace std;

int main() {
    Dict dict;
    Register item;

    Initialize(dict);

    cin >> item.Key;
    while(item.Key != 0) {
        Insert(item, dict);
        cin >> item.Key;
    }
    
    printf("Print Order:\n");
    PrintOrder(dict);
    cout << endl;

    cin >> item.Key;
    while(item.Key != 0) {
        Search(&item, dict);
        if(item.Key != 0) printf("Key %d found\n", item.Key);
        cin >>item. Key;
    }

    cin >> item.Key;
    while(item.Key != 0) {
        Remove(&item, dict);
        cout << "Processed item: " << item.Key << endl;
        cin >>item. Key;
    }

    printf("Print Order:\n");
    PrintOrder(dict);
    cout << endl;

    return 0;
}