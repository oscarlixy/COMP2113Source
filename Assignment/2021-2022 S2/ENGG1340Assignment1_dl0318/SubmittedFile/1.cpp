#include <iostream>
using namespace std;

bool isPalindrome(int x) {                          //mathematical method to get reversed number
    int reversed = 0;                               //define variables
    int x2 = x;
    while (x2 > 0) {
        reversed = reversed*10 + x2%10;             //get the last digit and add together during loop
        x2 = x2/10;                                 //find next last digit
    }
    return reversed == x;
}

bool isProduct(int x) {                             //bruteforce to check whether the number is product of two numbers
    for (int i = 100; i <= 999; i++) {              //form 100 to 999 (inclusive)
        for (int j = 100; j <= 999; j++) {          //form 100 to 999 (inclusive)
            if ((i*j) == x)
                return true;                        //return true is the number is product of two 3-digit numbers
        }
    }
    return false;                                   //return false if no true result *avoid unexpected bugs
}

int main() {
    int M,N;                                        //define variable
    char opt;
    cin >> M >> N >> opt;                           //input
    switch(opt){                                    //use switch instead of if to determine mode
        case 'p' :                                  //mode p
            for (int i = M; i <= N; i++){           //for loop to get all number with range from M to N
                if (isPalindrome(i) == 1)        	//*helper function: output the number which is Palindrome
                    cout << i << endl;
            }
            break;
        case 't' :                                  //mode t
            for (int i = M; i <= N; i++){           //for loop to get all number with range from M to N
                if (isProduct(i) == 1)           	//*helper function: output the number which is product of two 3-digit numbers
                    cout << i << endl;
            }
            break;
        case 'b' :                                  //mode b
            for (int i = M; i <= N; i++){           //for loop to get all number with range from M to N
                if (isProduct(i) == 1 && isPalindrome(i) == 1) //*helper function: output the number which is Palindrome and product of two 3-digit numbers
                    cout << i << endl;
            }
            break;
        default:;                                  //default option to avoid unexpected opt
    }
    return 0;
}
