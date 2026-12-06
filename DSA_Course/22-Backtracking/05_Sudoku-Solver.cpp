#include<iostream>
using namespace std;

int sudoku[9][9];

bool IsSafe(int row, int col, int num)
{
    // Check row and column

    for(int i = 0; i < 9; i++)
    {
        if(sudoku[row][i] == num)
            return false;

        if(sudoku[i][col] == num)
            return false;
    }

    // Find starting position of 3x3 subgrid

    int startRow = (row / 3) * 3;
    int startCol = (col / 3) * 3;

    // Check 3x3 subgrid

    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(sudoku[startRow + i][startCol + j] == num)
                return false;
        }
    }

    return true;
}

bool SolveSudoku()
{
    // Find an empty cell

    int row = -1;
    int col = -1;
    bool emptyFound = false;

    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            if(sudoku[i][j] == 0)
            {
                row = i;
                col = j;
                emptyFound = true;
                break;
            }
        }

        if(emptyFound)
            break;
    }

    // No empty cell means Sudoku is solved

    if(emptyFound == false)
        return true;

    // Try numbers from 1 to 9

    for(int num = 1; num <= 9; num++)
    {
        if(IsSafe(row, col, num))
        {
            sudoku[row][col] = num;

            if(SolveSudoku())
                return true;

            // Backtrack

            sudoku[row][col] = 0;
        }
    }

    return false;
}

void PrintSudoku()
{
    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            cout << sudoku[i][j] << " ";

            if((j + 1) % 3 == 0 && j != 8)
                cout << "| ";
        }

        cout << endl;

        if((i + 1) % 3 == 0 && i != 8)
            cout << "---------------------" << endl;
    }
}

int main()
{
    cout << "Enter Sudoku (use 0 for empty cells):\n";

    for(int i = 0; i < 9; i++)
    {
        for(int j = 0; j < 9; j++)
        {
            cin >> sudoku[i][j];

            if(sudoku[i][j] < 0 || sudoku[i][j] > 9)
            {
                cout << "Invalid Sudoku value";
                return 0;
            }
        }
    }

    if(SolveSudoku())
    {
        cout << "\nSolved Sudoku:\n";
        PrintSudoku();
    }
    else
    {
        cout << "\nNo solution exists";
    }

    return 0;
}

/*
sample input:-
0 0 8 0 0 0 0 0 0
4 9 0 1 5 7 0 0 2
0 0 3 0 0 4 1 9 0
1 8 5 0 6 0 0 2 0
0 0 0 0 2 0 0 6 0
9 6 0 4 0 5 3 0 0
0 3 0 0 7 2 0 0 4
0 4 9 0 3 0 0 5 7
8 2 7 0 0 9 0 1 3
*/