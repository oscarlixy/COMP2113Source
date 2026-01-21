#include <stdio.h>
#include <math.h>
#define PI 3.14159265


// Task 2. Build the GetSinCos() function

void GetSinCos(double *Sin, double *Cos, int d){
    *Sin = sin(d*PI/180);
    *Cos = cos(d*PI/180);
}

int main(){
    
 double dSin;
 
 double dCos;
 
 int degree;
 
 // Task 1. Read in user input to variable degree
 scanf("%d", &degree);
 // Task 3. Call the GetSinCos() function
 GetSinCos(&dSin, &dCos, degree);
 printf( "The sin is %g \n",dSin );
 
 printf( "The cos is %g \n",dCos );

 return 0;
}
