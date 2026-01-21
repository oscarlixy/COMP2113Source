#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

const double e=2.72;

// IMPORTANT:  Do NOT change any of the function headers
//             It means that you will need to use the function headers as is

// Function: sigmoid activation function
// Input: double x: the input of sigmoid activation function
// Output: the output of sigmoid activation function
double sigmoid(double x)
{
    return 1/(1+pow(e, -x));
}

// Function: tanh activate function
// Input: double x: the input of tanh activation function
// Output: double: the output of tanh activation function.
double tanh(double x)
{
    return 2*sigmoid(2*x)-1;
}

// Function: compute the next hidden value in an RNN cell
// Input: double x: current input value
//        double h: current hidden status in RNN cell
// Output: double: next hidden value in RNN cell
double ComputeH(double x, double h)
{
    return tanh(0.5*x - 2*h);
}

// Function: compute the output value at current time step
// Input: double x: current input value
//        double h: current hidden status in RNN cell
// Output: double: current output value
double ComputeO(double x, double h)
{
    return sigmoid(0.1*x + 1.5*h);
}

// Function: print the values stored in a 1D-array to screen
// Input: double xs[100]: the value of the sequence
//        int seq_len: the length of the sequence
void PrintSeqs(double xs[100], int seq_len)
{
    for (int i = 1; i < seq_len+1; i++){
        cout << fixed << setprecision(10) << xs[i] << " ";
    }
}

// Function: main function
int main()
{
    int T;                                            		// 1 <= T <= 100
    double h0;                                              //initial hidden state
    cin >> T >> h0;                                         //get input
    double seq_x[10000];
    double seq_h[10000];
    double seq_o[10000];                					//initial sequences of x, h, and o
    seq_h[0] = h0;                                          //assign h0 to seq_h as the first value

    for (int i = 0; i < T; i++){
        cin >> seq_x[i];                                    //store input sequences to seq_x
    }

    for (int i = 1; i < T+1; i++){                          //compute h and o
        seq_h[i] = ComputeH(seq_x[i-1], seq_h[i-1]);  		//use the formula provided to call function "ComputeH"
        seq_o[i] = ComputeO(seq_x[i-1], seq_h[i-1]);  		//use the formula provided to call function "ComputeO"
    }
    //seq_h[i] = tanh(0.5*seq_x[i-1] - 2*seq_h[i-1]);
    //seq_o[i] = sigmoid(0.1*seq_x[i-1]+1.5*seq_h[i-1]);

    PrintSeqs(seq_h, T);                        //output sequences
    cout << endl;
    PrintSeqs(seq_o, T);                        //output sequences
    cout << endl;
}
