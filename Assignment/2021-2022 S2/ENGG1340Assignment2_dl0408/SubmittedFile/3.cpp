#include <iostream>
#include <string>
#include <sstream>

/**
 * A morse code decoder.
 */

using namespace std;

// IMPORTANT:  Do NOT change any of the function headers
//             It means that you will need to use the function headers as is
//             You may add other functions wherever appropriate


/**
 * Decode the morse code `s` and return the text character
 */
string morseCodeToText(const string& s) {
	string text;
    string T;
    stringstream S(s);
    while (getline(S, T, '|')) {                    //separate string using stringstream and getline
        if (T == "._")                                          //Thw whole part using if-else-if to determine the morsecode and convert to Text and add to "text".
            text += 'A';
        else if (T == "_...")
            text += 'B';
        else if (T == "_._.")
            text += 'C';
        else if (T == "_..")
            text += 'D';
        else if (T == ".")
            text += 'E';
        else if (T == ".._.")
            text += 'F';
        else if (T == "__.")
            text += 'G';
        else if (T == "....")
            text += 'H';
        else if (T == "..")
            text += 'I';
        else if (T == ".___")
            text += 'J';
        else if (T == "_._")
            text += 'K';
        else if (T == "._..")
            text += 'L';
        else if (T == "__")
            text += 'M';
        else if (T == "_.")
            text += 'N';
        else if (T == "___")
            text += 'O';
        else if (T == ".__.")
            text += 'P';
        else if (T == "__._")
            text += 'Q';
        else if (T == "._.")
            text += 'R';
        else if (T == "...")
            text += 'S';
        else if (T == "_")
            text += 'T';
        else if (T == ".._")
            text += 'U';
        else if (T == "..._")
            text += 'V';
        else if (T == ".__")
            text += 'W';
        else if (T == "_.._")
            text += 'X';
        else if (T == "_.__")
            text += 'Y';
        else if (T == "__..")
            text += 'Z';
        else if (T == ".____")
            text += '1';
        else if (T == "..___")
            text += '2';
        else if (T == "...__")
            text += '3';
        else if (T == "...._")
            text += '4';
        else if (T == ".....")
            text += '5';
        else if (T == "_....")
            text += '6';
        else if (T == "__...")
            text += '7';
        else if (T == "___..")
            text += '8';
        else if (T == "____.")
            text += '9';
        else if (T == "_____")
            text += '0';
        else if (T.empty())                                                       //if the case is ||, which mean no content in T at the moment, convert it to a space
            text += " ";
    }
	return text;                                                                //return text
}

int main()
{
		string s;                                                               //define string s
		cin >> s;                                                               //user input string
		cout << morseCodeToText(s) << '\n';                                     //call function
    return 0;
}
