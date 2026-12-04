#include<iostream>
using namespace std;

int board[20][20];
int countSolutions = 0;

bool IsSafe(int row, int col, int n)
{
    // Check same column

    for(int i = 0; i < row; i++)
    {
        if(board[i][col] == 1)
            return false;
    }

    // Check upper-left diagonal

    for(int i = row - 1, j = col - 1;
        i >= 0 && j >= 0; i--, j--)
    {
        if(board[i][j] == 1)
            return false;
    }

    // Check upper-right diagonal

    for(int i = row - 1, j = col + 1;
        i >= 0 && j < n; i--, j++)
    {
        if(board[i][j] == 1)
            return false;
    }

    return true;
}

void PrintBoard(int n)
{
    countSolutions++;

    cout << "\nSolution " << countSolutions << ":\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(board[i][j] == 1)
                cout << "Q ";
            else
                cout << ". ";
        }

        cout << endl;
    }
}

void NQueens(int row, int n)
{
    // All queens have been placed

    if(row == n)
    {
        PrintBoard(n);
        return;
    }

    for(int col = 0; col < n; col++)
    {
        if(IsSafe(row, col, n))
        {
            board[row][col] = 1;

            NQueens(row + 1, n);

            // Backtrack

            board[row][col] = 0;
        }
    }
}

int main()
{
    int n;

    cout << "Enter number of queens: ";
    cin >> n;

    if(n <= 0 || n > 20)
    {
        cout << "Invalid board size";
        return 0;
    }

    NQueens(0, n);

    cout << "\nTotal solutions: " << countSolutions;

    return 0;
}