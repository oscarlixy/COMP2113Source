#include <stdio.h>
#include <string.h>


int main(){
    char input_str[31],temp;                                             //define variable
    int s1 = 0;
    int s2;
    int s3 = 0;
    scanf("%s",input_str);                            //use scanf to get string input
    int n = strlen(input_str)-1;                     //get string length
    for (int i = 0; i< strlen(input_str)/2; i++){   //reverse string part
        temp = input_str[i];
        input_str[i] = input_str[n];
        input_str[n--] = temp;
    }
    printf("%s",input_str);
    for (int i = 0; i < strlen(input_str); i++){              //using for loop to loop over the string (char array)
        if (i%2 == 0)                                             //if it is odd digits
            s1 += input_str[i]-48;                               //as c treat it as ascii code,-48 to get actual value
        else{                                                    //else it is even digits
            s2 = (input_str[i]-48)*2;                           //get the multiples of even digits
            s3 += s2 / 10;                                      //get the tens digit and add it to s3
            s3 += s2 % 10;                                     //get the units digit and add it to s3
        }
    }
    printf("\n%d",s1);                                  //print out s1
    printf(" %d",s3);                                   //print out s3
    if ((s1+s3)%10 == 0)                                      //check whether it is divisible by 10
        printf("\nvalid\n");                             //return valid if yes
    else
        printf("\ninvalid\n");                           //return invalid if not
    return 0;
}

