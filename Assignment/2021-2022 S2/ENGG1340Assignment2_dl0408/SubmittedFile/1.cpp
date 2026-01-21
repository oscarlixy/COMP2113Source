/* Requirement
Names of the input Pokémon, one on each line, in the following order:
    In descending order of length of Pokémon name.
    If two Pokémon names are of the same length, then the two names will be printed in lexicographical order (case insensitive).
*/

#include <bits/stdc++.h>
#include <string.h>

using namespace std;

void SelectionSortArray(char words[][100], int length){
    //Find minimum element
    char MinEle[100];                                                    //define minimum element array
    for (int i = 0; i < length-1; i++){
        int MinIdx = i;                                                   //Assume the minimum index is i
        strcpy(MinEle, words[i]);                            //copy the word[i] to MinEle
        for (int j = i+1; j < length; j++){                              //another loop for find next element to compare with current element
            if (strlen(MinEle) > strlen(words[j])){              //if length of MinEle is larger than words[j]. i.e. words[j] is smaller
                strcpy(MinEle, words[j]);                       //copy word[j] to MinEle
                MinIdx = j;                                                 //Index of MinEle = j
            }
            else if (strlen(MinEle) == strlen(words[j]))        //consider the case of length of MinEle is same as words[j]
                if (strcasecmp(MinEle , words[j]) < 0){          //compare lexicographical order (case-insensitive)
                    strcpy(MinEle, words[j]);                   //copy word[j] to MinEle
                    MinIdx = j;                                             //Index of MinEle = j
                }
        }
        if (MinIdx != i){                                              //if the MinEle is not the current element
            char temp[100];                                                 //define temp char array
            strcpy(temp, words[i]);                             //swap element part
            strcpy(words[i], words[MinIdx]);
            strcpy(words[MinIdx], temp);
        }
    }
}

int main() {
    char words[30][100];                                              //define a 2d char array to store inputs words(maximum 30 words and 100 chars)
    string input;                                                     //define a string as input
    int count = 0;                                                    //define a int to count number of input
    for (int i = 0; i < 30; i++) {
        getline(cin, input);
        if (input == "???")                                            //if input == "???", break the function
            break;
        else{
            strcpy(words[i], input.c_str());               //else input != "???" copy input into words array
            count++;                                                    //number of input +1
        }
    }
    SelectionSortArray(words, count);                           //using function to sort the order
    for (int i = count-1; i >= 0; i--){
        cout << words[i] << endl;                                     //print the sorted words array
    }
    return 0;
}
