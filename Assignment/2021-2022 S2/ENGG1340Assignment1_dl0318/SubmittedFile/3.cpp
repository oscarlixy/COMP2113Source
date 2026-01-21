#include <iostream>

using namespace std;

const int MAXLEN = 50;  // max length for input sequence of characters
const int MAXKEY = 10;  // max length for key

//The whole task based on the properties of char, C++ can simply covert char to Ascii code
void ShiftCipher(char s,int n, const char text[], const char key[], char cipher[]){
    switch(s){
        case 'e' :
            for (int i = 0; text[i] != '\0'; i++){
                if (text[i] > 64 && text[i] < 91){              //upper case
                    cipher[i] = text[i] + key[i%n] - 65;        //y = x + k mod 26
                    if (cipher[i] > 90)                         //make sure the encrypted text is alphabet
                        cipher[i] = cipher[i] - 26;
                    cipher[i] = cipher[i] + 32;                 //convert the upper case to lower case
                }
                else if (text[i] > 96 && text[i] < 123){        //lower case
                    cipher[i] = text[i] + key[i%n] - 65;        //y = x + k mod 26
                    if (cipher[i] > 122)                        //make sure the encrypted text is alphabet
                        cipher[i] = cipher[i] - 26;
                    cipher[i] = cipher[i] - 32;                 //convert the lower case to upper case
                    }
                else
                    cipher[i] = text[i];                        //the non-alphabet char should not change
                }
            break;                                              //break to avoid keep running other case
        case 'd' :
            for (int i = 0; text[i] != '\0'; i++){
                if (text[i] > 64 && text[i] < 91){              //upper case
                    cipher[i] = text[i] - key[i%n] + 65;        //y = x - k mod 26
                    if (cipher[i] < 65)                         //make sure the encrypted text is alphabet
                        cipher[i] = cipher[i] + 26;
                    cipher[i] = cipher[i] + 32;                 //convert the upper case to lower case
                }
                else if (text[i] > 96 && text[i] < 123){        //lower case
                    cipher[i] = text[i] - key[i%n] + 65;        //y = x + k mod 26
                    if (cipher[i] < 97)                         //make sure the encrypted text is alphabet
                        cipher[i] = cipher[i] + 26;
                    cipher[i] = cipher[i]-32;                   //convert the lower case to upper case
                }
                else
                    cipher[i] = text[i];                        //the non-alphabet char should not change
            }
            break;                                              //break to avoid keep running other case
        default:;                                               //default case for switch, avoid unexpected bugs
    }
}

int main()
{
    char s;                                     // 'e' for encryption, 'd' for decryption
    int n;                                      // number of key character
    char text[MAXLEN];                          // the sequence of characters to encrypt/decrypt
    char key[MAXKEY];                           // the key
    char cipher[MAXLEN];                        //define a char array to store encrypted text/decrypted text
    cin >> s;
    for (int i = 0; i <= MAXLEN; i++){          //using for loop to get all input
        char input;
        cin >> input;
        text[i] = input;
        if (input == '!') {                     //break the for loop if the input is !
            text[i + 1] = '\0';                 //the last char in array should be '\0' to avoid bugs
            break;
        }
    }
    cin >> n;
    for (int i = 0; i <= MAXKEY; i++) {         //using for loop to get all input
        char input;
        cin >> input;
        key[i] = input;
        if (i == n - 1) {                       //break the for loop if the array's length is equal n
            key[i + 1] = '\0';                  //the last char in array should be '\0' to avoid bugs
            break;
        }
    }
    ShiftCipher(s, n, text, key, cipher);       //call ShiftCipher to encrypt/decrypt text
    for (int i = 0; text[i] != '\0'; i++)
        cout << cipher[i];                             //output the encrypt/decrypt text
    cout << endl;
}
