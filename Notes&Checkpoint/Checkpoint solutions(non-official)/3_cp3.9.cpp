#include <iostream>
using namespace std;

int main()
{
   double input;
   double total;
   int num = 0;
   for (int i = 0; i >= 0; i++) {
       cin >> input;
       if (input == -1)
           break;
       else {
           total += input;
           num++;
       }
   }
   cout << total/num << endl;
}
