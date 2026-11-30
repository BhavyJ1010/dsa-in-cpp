#include<iostream>
#include<algorithm>
using namespace std;

int memo[101][10001];

// Recursive approach

int KnapsackRecursive(int wt[], int val[], int n, int capacity)
{
    if(n == 0 || capacity == 0)
        return 0;

    if(wt[n - 1] <= capacity)
    {
        int include = val[n - 1] +
                      KnapsackRecursive(wt, val, n - 1,
                                        capacity - wt[n - 1]);

        int exclude = KnapsackRecursive(wt, val, n - 1, capacity);

        return max(include, exclude);
    }

    return KnapsackRecursive(wt, val, n - 1, capacity);
}

// Memoization approach

int KnapsackMemo(int wt[], int val[], int n, int capacity)
{
    if(n == 0 || capacity == 0)
        return 0;

    if(memo[n][capacity] != -1)
        return memo[n][capacity];

    if(wt[n - 1] <= capacity)
    {
        int include = val[n - 1] +
                      KnapsackMemo(wt, val, n - 1,
                                   capacity - wt[n - 1]);

        int exclude = KnapsackMemo(wt, val, n - 1, capacity);

        memo[n][capacity] = max(include, exclude);
    }
    else
    {
        memo[n][capacity] =
            KnapsackMemo(wt, val, n - 1, capacity);
    }

    return memo[n][capacity];
}

// Tabulation approach

int KnapsackTabulation(int wt[], int val[], int n, int capacity)
{
    int dp[101][10001] = {0};

    for(int i = 1; i <= n; i++)
    {
        for(int w = 1; w <= capacity; w++)
        {
            if(wt[i - 1] <= w)
            {
                int include = val[i - 1] + dp[i - 1][w - wt[i - 1]];
                int exclude = dp[i - 1][w];

                dp[i][w] = max(include, exclude);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    return dp[n][capacity];
}

int main()
{
    int n, capacity;

    cout << "Enter number of objects: ";
    cin >> n;

    if(n < 0 || n > 100)
    {
        cout << "Invalid number of objects";
        return 0;
    }

    int wt[101], val[101];

    cout << "Enter weight and profit of each object:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> wt[i] >> val[i];

        if(wt[i] <= 0 || val[i] < 0)
        {
            cout << "Invalid weight or profit";
            return 0;
        }
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    if(capacity < 0 || capacity > 10000)
    {
        cout << "Invalid capacity";
        return 0;
    }

    cout << "\nRecursive: "
         << KnapsackRecursive(wt, val, n, capacity);

    for(int i = 0; i <= n; i++)
        for(int j = 0; j <= capacity; j++)
            memo[i][j] = -1;

    cout << "\nMemoization: "
         << KnapsackMemo(wt, val, n, capacity);

    cout << "\nTabulation: "
         << KnapsackTabulation(wt, val, n, capacity);

    return 0;
}
