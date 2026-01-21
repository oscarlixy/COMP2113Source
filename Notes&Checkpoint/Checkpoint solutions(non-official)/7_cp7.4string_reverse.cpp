#include <iostream>
#include <string>

using namespace std;

/*
// iterative version
string reverse( string s )
{
	string r = "";

	for (int i = 0; i < s.length(); ++i)
		r = s[i] + r;

	return r;
}
*/
// recursive version?

string reverse(string str) {
    int n = str.size();
    if (str.size() == 1)
        return str;
    else
        return str[n-1] + reverse(str.substr(0,n-1));
}



int main()
{
	string s;
	cin >> s;
	cout << "String in reverse = " << reverse(s) << endl;
	return 0;

}