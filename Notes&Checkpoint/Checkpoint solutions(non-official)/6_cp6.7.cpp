#include <string>
#include <iostream>
#include <cctype>


using namespace std;
int main()
{
    bool flag = true;
    string input;
    getline(cin, input);
    string input2;
    for (int i = 0; i < input.size(); i++){
        if (isalpha(input[i]))
            input2 += tolower(input[i]);
    }
    for (int i = 0; i < input2.size()/2; i++){
        if (input2[i] != input2[input2.size()-i-1])
            flag = false;
    }
    if (flag)
        cout << "The input string is a palindrome." << endl;
    else
        cout << "The input string is not a palindrome." << endl;
}