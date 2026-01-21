#include<stdio.h>
#include<string.h>
// Task2. Build the toLower() function here.
void toLower(char a[]){
    for (int i = 0 ; i < strlen(a); i++){
        if (a[i] >= 'A' && a[i] <= 'Z'){
            a[i] = a[i] + 'a' - 'A';
        }
    }
}

int main(){
 char input[100];
 // Task 1. Read in user input to the char array input.
 scanf("%s", input);
 toLower(input);
 // Task 3. Call the toLower function.
 printf("%s",input);
}
