#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

double mean = 0;
double CalculateMean(double data[], double &mean){
    double sum;
    for (int i = 0; i < 5; i++){
        sum += data[i];
    }
    mean = sum/5;
    return mean;
}

double CalculateSD(double data[], double &mean){
    double SD;
    for (int i = 0; i < 5; i++){
        SD += pow(data[i] - mean, 2);
    }
    return sqrt(SD/5);
}

int main(){
    double data[5];
    for(int i = 0; i < 5; i++){
        cin >> data[i];
    }
    cout << "Mean = " << fixed << setprecision(2) << CalculateMean(data, mean) << endl;
    cout << "Standard deviation = " << fixed << setprecision(2) << CalculateSD(data, mean);
}