#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;


int main() {
    string date;
    double temp;
    int tmp;
    ifstream tempdata;
    ofstream output;
    tempdata.open("temperature.txt", ios::in);
    while(!tempdata.eof()){
        double sum = 0, count = 0;
        tempdata >> date;
        for (int i = 0; i < 24; i++){
            tempdata >> temp;
            sum += temp;
            count++;
        }
        if(tempdata.eof()) break;
        output.open("average.txt", ios::app);
        output << date << " " << fixed << setprecision(1) << sum/count << endl;
        output.close();
    }
	return 0;
}