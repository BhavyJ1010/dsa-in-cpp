#include<iostream>
#include<climits>
using namespace std;

int p[101];
long long memo[101][101];

// Recursive approach

long long MCMRecursive(int i, int j)
{
    if(i == j)
        return 0;

    long long minCost = LLONG_MAX;

    for(int k = i; k < j; k++)
    {
        long long cost = MCMRecursive(i, k) +
                         MCMRecursive(k + 1, j) +
                         1LL * p[i - 1] * p[k] * p[j];

        if(cost < minCost)
            minCost = cost;
    }

    return minCost;
}

// Memoization approach

long long MCMMemo(int i, int j)
{
    if(i == j)
        return 0;

    if(memo[i][j] != -1)
        return memo[i][j];

    long long minCost = LLONG_MAX;

    for(int k = i; k < j; k++)
    {
        long long cost = MCMMemo(i, k) +
                         MCMMemo(k + 1, j) +
                         1LL * p[i - 1] * p[k] * p[j];

        if(cost < minCost)
            minCost = cost;
    }

    memo[i][j] = minCost;

    return memo[i][j];
}

// Tabulation approach

long long MCMTabulation(int n)
{
    long long dp[101][101] = {0};

    for(int length = 2; length <= n; length++)
    {
        for(int i = 1; i <= n - length + 1; i++)
        {
            int j = i + length - 1;

            dp[i][j] = LLONG_MAX;

            for(int k = i; k < j; k++)
            {
                long long cost = dp[i][k] +
                                 dp[k + 1][j] +
                                 1LL * p[i - 1] * p[k] * p[j];

                if(cost < dp[i][j])
                    dp[i][j] = cost;
            }
        }
    }

    return dp[1][n];
}

int main()
{
    int n;

    cout << "Enter number of matrices: ";
    cin >> n;

    if(n <= 0 || n > 100)
    {
        cout << "Invalid number of matrices";
        return 0;
    }

    cout << "Enter " << n + 1 << " dimensions:\n";

    for(int i = 0; i <= n; i++)
    {
        cin >> p[i];

        if(p[i] <= 0)
        {
            cout << "Dimensions must be positive";
            return 0;
        }
    }

    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= n; j++)
            memo[i][j] = -1;

    cout << "\nRecursive: "
         << MCMRecursive(1, n);

    cout << "\nMemoization: "
         << MCMMemo(1, n);

    cout << "\nTabulation: "
         << MCMTabulation(n);

    return 0;
}