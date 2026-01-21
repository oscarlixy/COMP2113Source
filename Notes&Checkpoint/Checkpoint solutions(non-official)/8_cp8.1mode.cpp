#include <iostream>

using namespace std;
int getMaxPos(int arr[], int length){
    int i, pos;
    pos = 0;
    for (i = 1; i < length; i++){
        if (arr[i]>arr[pos])
            pos = i;
    }
    return pos;
}


int main() {
    int SIZE;
    cin >> SIZE;
    int *set = new int[SIZE];
    for (int i = 0; i < SIZE; i++){
        cin >> set[i];
    }
    int count[1000], i;
    for (int i = 0; i < 1000; i++){
        count[i] = 0;
    }
    for (int i = 0; i < SIZE; i++){
        count[set[i]]++;
    }
    int mode = getMaxPos(count, 1000);
    cout << "The mode of the set is " << mode;
}