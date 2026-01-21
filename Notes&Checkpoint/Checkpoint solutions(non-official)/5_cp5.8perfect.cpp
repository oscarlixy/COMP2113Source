/*
   This program prints out the perfect numbers between 1 and N
*/

#include <iostream>
using namespace std;

const int N = 1000;

bool isPerfect(int j) {
    int divisor = 0;
    int sum = 0;
    for (int i = 1; i < j; i++) {
        divisor = j % i;
        if (divisor == 0)
            sum += i;
    }
    if (sum == j)
        return true;
    return false;
}


int main()
{
	cout << "For the integers from 1 to " << N << ":\n";

	for (int j = 2; j <= N; ++j)
		if (isPerfect(j))
			cout << j << " is perfect\n";

	cout << endl;

	return 0;
}