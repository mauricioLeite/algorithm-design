#include <iostream>
#include "../common/TypeList.h"

using namespace std;

void ReadItem(Register *item) {
    cin >> item->Key;
    cin >> item->FinalGrade;
    for (int i = 0; i < NOptions; i++) {
        cin >> item->Options[i];
    }
}

int main() {
    Register item;
    TypeList Classification[11], Approved[NCourses], Failed;
    int capacity[NCourses];
    bool placed;

    for(int i = 0; i < NCourses; i++) {
        cin >> capacity[i];
    }

    for(int i = 0; i < 11; i++) {
        InitializeList(&Classification[i]);
    }

    for(int i = 0; i < NCourses; i++) {
        InitializeList(&Approved[i]);
    }
    InitializeList(&Failed);

    ReadItem(&item);
    while(item.Key != 0){
        InsertItem(item, &Classification[item.FinalGrade]);
        ReadItem(&item);
    }

    for(int grade = 10; grade >= 0; grade--) {
        while(!IsListEmpty(Classification[grade])) {
            RemoveItem(Classification[grade].First, &Classification[grade], &item);
            placed = false;
            for(int i = 0; i < NOptions && !placed; i++){
                if(capacity[item.Options[i]-1] > 0){
                    InsertItem(item, &Approved[item.Options[i]-1]);
                    capacity[item.Options[i]-1]--;
                    placed = true;
                }
            }
            if(!placed) InsertItem(item, &Failed);
        }
    }
    
    for(int i = 0; i < NCourses; i++) {
        cout << "Approved in Course " << (i + 1) << ":\n";
        PrintList(Approved[i]);
    }

    cout << "Failed Students:\n";
    PrintList(Failed);

    return 0;
}