#include <iostream>
#include <cmath>
using namespace std;


int main(){
    int a[15];
    int num;
    cin >> num;
    for (int i = 0; i < num; i++){
        a[i] = i*i;
        if(i == 14)
            break;
    }
    if(num < 15){
        for (int j = num; j < num+5; j++){
            a[j] = 0;
            if(j == 14)
                break;
        }
        if (num+5 < 15){
            for (int k = num+5; k < 15; k++){
                a[k] = pow(3,k);
            }
        }
    }
    for(int i = 0; i < 15; i++){
        cout << a[i] << " ";
    }
    return 0;
}