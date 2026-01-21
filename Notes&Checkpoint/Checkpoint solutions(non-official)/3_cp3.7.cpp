#include <iostream>
#include <string>
using namespace std;

int main() {
    string input;
    cin >> input;
    for (int i = 0; i <= input.length()-1; i++) {
        cout << input[i];
        if (i != input.length()-1)
            cout << ",";
    }
}


    //int main() {
    //int a;
    //int b = 100000;
    //cin >> a;
    //for (int i = 0; i >= 0; i++) {
    //    if (i == 5) break;
    //    cout << a%b/(b/10);
    //    if (i != 4)
    //        cout << ",";
    //    b = b/10;
    //}
    //}
//cout << a%100000/10000 << "," << a%10000/1000 << "," << a%1000/100 << "," << a%100/10 << "," << a%10 << endl;