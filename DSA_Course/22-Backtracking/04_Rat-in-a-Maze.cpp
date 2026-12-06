#include<iostream>
#include<string>
using namespace std;

int maze[20][20];
bool visited[20][20];

int countPaths = 0;

void RatInMaze(int row, int col, int n, string path)
{
    // Check boundaries and blocked or visited cells

    if(row < 0 || col < 0 || row >= n || col >= n ||
       maze[row][col] == 0 || visited[row][col] == true)
    {
        return;
    }

    // Destination reached

    if(row == n - 1 && col == n - 1)
    {
        countPaths++;
        cout << path << endl;
        return;
    }

    visited[row][col] = true;

    // Move Down

    RatInMaze(row + 1, col, n, path + "D");

    // Move Left

    RatInMaze(row, col - 1, n, path + "L");

    // Move Right

    RatInMaze(row, col + 1, n, path + "R");

    // Move Up

    RatInMaze(row - 1, col, n, path + "U");

    // Backtrack

    visited[row][col] = false;
}

int main()
{
    int n;

    cout << "Enter maze size: ";
    cin >> n;

    if(n <= 0 || n > 20)
    {
        cout << "Invalid maze size";
        return 0;
    }

    cout << "Enter maze (1 = open, 0 = blocked):\n";

    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < n; j++)
        {
            cin >> maze[i][j];

            if(maze[i][j] != 0 && maze[i][j] != 1)
            {
                cout << "Invalid maze value";
                return 0;
            }

            visited[i][j] = false;
        }
    }

    cout << "\nPossible paths:\n";

    if(maze[0][0] == 0 || maze[n - 1][n - 1] == 0)
    {
        cout << "No path exists";
    }
    else
    {
        RatInMaze(0, 0, n, "");

        if(countPaths == 0)
            cout << "No path exists";
    }

    cout << "\nTotal paths: " << countPaths;

    return 0;
}