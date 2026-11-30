#include<iostream>
#include<string>
#include<algorithm>
using namespace std;

int memo[101][101];

// Recursive approach

int LCSRecursive(string X, string Y, int m, int n)
{
    if(m == 0 || n == 0)
        return 0;

    if(X[m - 1] == Y[n - 1])
        return 1 + LCSRecursive(X, Y, m - 1, n - 1);

    return max(LCSRecursive(X, Y, m - 1, n),
               LCSRecursive(X, Y, m, n - 1));
}

// Memoization approach

int LCSMemo(string X, string Y, int m, int n)
{
    if(m == 0 || n == 0)
        return 0;

    if(memo[m][n] != -1)
        return memo[m][n];

    if(X[m - 1] == Y[n - 1])
    {
        memo[m][n] = 1 + LCSMemo(X, Y, m - 1, n - 1);
    }
    else
    {
        memo[m][n] = max(LCSMemo(X, Y, m - 1, n),
                         LCSMemo(X, Y, m, n - 1));
    }

    return memo[m][n];
}

// Tabulation approach

int LCSTabulation(string X, string Y, int m, int n)
{
    int dp[101][101] = {0};

    for(int i = 1; i <= m; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            if(X[i - 1] == Y[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];

            else
                dp[i][j] = max(dp[i - 1][j],
                               dp[i][j - 1]);
        }
    }

    // Reconstruct one LCS from the table.

    string lcs = "";

    int i = m;
    int j = n;

    while(i > 0 && j > 0)
    {
        if(X[i - 1] == Y[j - 1])
        {
            lcs = X[i - 1] + lcs;
            i--;
            j--;
        }
        else if(dp[i - 1][j] >= dp[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }

    cout << "LCS: " << lcs << endl;

    return dp[m][n];
}

int main()
{
    string X, Y;

    cout << "Enter first string: ";
    cin >> X;

    cout << "Enter second string: ";
    cin >> Y;

    int m = X.length();
    int n = Y.length();

    if(m > 100 || n > 100)
    {
        cout << "String length must not exceed 100";
        return 0;
    }

    cout << "\nRecursive: "
         << LCSRecursive(X, Y, m, n);

    for(int i = 0; i <= m; i++)
        for(int j = 0; j <= n; j++)
            memo[i][j] = -1;

    cout << "\nMemoization: "
         << LCSMemo(X, Y, m, n);

    cout << "\nTabulation: "
         << LCSTabulation(X, Y, m, n);

    return 0;
}