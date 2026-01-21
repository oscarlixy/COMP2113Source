// use https://www.sudoku-solutions.com/ to generate a board
// this website also supports using particular techniques to solve for a board
// from preferences, choose Naked-Singles only or partial solving
// then click "Solve Partially", you may then cross-check with your progran output

#include <iostream>

using namespace std;

// IMPORTANT:  Do NOT change any of the function headers
//             It means that you will need to use the function headers as is
//             You may add other functions wherever appropriate

// get user input and store the game board in the 2D array b
void ReadBoard( int b[][9] )
{
    int Input;
    for (int i = 0; i < 9; i++){
        for (int j = 0; j < 9; j++){
            cin >> Input;
            b[i][j] = Input;
        }
    }
}

// display the game board stored in the 2D array b
void PrintBoard( int b[][9] )
{
    for (int i = 0; i < 9; i++){
        for (int j = 0; j < 9; j++){                                        //nested for loop to print all value in array b
            if (b[i][j] == 0)
                cout << "x" << " ";                                         //if the value is 0, print x
            else
                cout << b[i][j] << " ";                                     //if not 0, print the corresponding value
            if ((j+1) % 3 == 0 && j+1 < 9)
                cout << "| ";                                               //formatting
        }
        cout << endl;
        if ((i+1) % 3 == 0 && i+1 < 9)
            cout << "------+-------+-------" << endl;                       //formatting
    }
}
// Check whether the corresponding cell can only be filled with one number
int CheckSingle(int b[][9], int row, int col){
    int temp_count = 0;
    int temp_Num = 0;
    for (int Num = 1; Num < 10; Num++){                                   //for loop to loop all the value in the board,if the value does not appear in the board, count+1
        int count = 0;
        for (int i = 0; i < 9; i++)                                        //check Row
            if (b[row][i] == Num)
                count++;
        for (int i = 0; i < 9; i++)                                       //check Column
            if (b[i][col] == Num)
                count++;
        int StartRow = row - row % 3;                                    //check 3x3 grid
        int StartCol = col - col % 3;
        for (int i = 0; i < 3; i++){
            for (int j = 0; j < 3; j++){
                if (b[i+StartRow][j+StartCol] == Num)
                    count++;
            }
        }
        if (count == 0){                                                //if count = 0, means the value does not appear in the board before
            temp_count++;                                               //temp_count +1
            temp_Num = Num;                                             //assign Num to temp_Num
        }
    }
    if (temp_count == 1)                                                //if temp_count = 1, means only one possible number can assign
        return temp_Num;                                                //return the number
    return 0;                                                           //if more than one number can fill into cell, return 0
}


// solve a game board stored in b using the Naked Single technique only
// the (partial) solution is stored in the input array b

void SolveBoard( int b[][9] )
{
    flag_solve:                                                         //a label for loop again purpose
    for (int i = 0; i < 9; i++){                                        //loop over the array
        for (int j = 0; j < 9; j++){
            if (b[i][j] == 0){                                         //only check the cell with 0
                int result = CheckSingle(b, i, j);            //if the returned value is not 0, mean only one number can filled into cell
                if (result != 0){
                    b[i][j] = result;                                  //assign the returned value to the cell
                    goto flag_solve;                                   //apply the Naked Single technique to the empty cells repeatedly, go to the label and loop again as board changed
                }
            }
        }
    }
}

// You do not need to change anything in the main() function
int main()
{
  int board[9][9];    // the 9x9 game board
  ReadBoard( board );
  cout << "Input Sudoku board:" << endl;
  PrintBoard( board );
  // solve the board using the naked single technique only
  SolveBoard( board );
  cout << endl;
  cout << "Final Sudoku board:" << endl;
  PrintBoard( board );
  return 0;
}
