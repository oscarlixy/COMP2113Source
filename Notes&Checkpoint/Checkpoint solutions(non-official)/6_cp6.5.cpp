#include <iostream>
#include <cmath>
using namespace std;

double var(int N, double a[]){
    double sum = 0.0;
    double variance = 0.0;
    for (int i = 0; i < N; i++){
        sum += a[i];
    }
    for (int j = 0; j < N; j++){
        variance += pow(a[j]-(sum/N), 2);
    }
    return variance/N;
}

int main(){
   int N;
   double arr[20] = {0};
   cin >> N;
   for (int i = 0; i < N; i++){
       cin >> arr[i];
   }
   cout << "Variance = " << var(N, arr);
}