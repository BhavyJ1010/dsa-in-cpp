#include<iostream>
#include<climits>
#include<algorithm>
using namespace std;

// Brute Force: O(n^3)

long long MaxSubarrayBrute(int A[], int n)
{
    long long maxSum = LLONG_MIN;

    for(int i = 0; i < n; i++)
    {
        for(int j = i; j < n; j++)
        {
            long long sum = 0;

            for(int k = i; k <= j; k++)
                sum += A[k];

            if(sum > maxSum)
                maxSum = sum;
        }
    }

    return maxSum;
}

// Improved approach: O(n^2)

long long MaxSubarrayImproved(int A[], int n)
{
    long long maxSum = LLONG_MIN;

    for(int i = 0; i < n; i++)
    {
        long long sum = 0;

        for(int j = i; j < n; j++)
        {
            sum += A[j];

            if(sum > maxSum)
                maxSum = sum;
        }
    }

    return maxSum;
}

// Dynamic Programming: O(n)

long long MaxSubarrayDP(int A[], int n)
{
    long long dp[1001];

    dp[0] = A[0];

    long long maxSum = dp[0];

    for(int i = 1; i < n; i++)
    {
        dp[i] = max((long long)A[i],
                    dp[i - 1] + A[i]);

        if(dp[i] > maxSum)
            maxSum = dp[i];
    }

    return maxSum;
}

// Kadane's Algorithm: O(n)

long long Kadane(int A[], int n)
{
    long long currentSum = A[0];
    long long maxSum = A[0];

    for(int i = 1; i < n; i++)
    {
        currentSum = max((long long)A[i],
                         currentSum + A[i]);

        if(currentSum > maxSum)
            maxSum = currentSum;
    }

    return maxSum;
}

// Find maximum crossing sum for Divide and Conquer.

long long MaxCrossingSum(int A[], int low, int mid, int high)
{
    long long sum = 0;
    long long leftSum = LLONG_MIN;

    for(int i = mid; i >= low; i--)
    {
        sum += A[i];

        if(sum > leftSum)
            leftSum = sum;
    }

    sum = 0;
    long long rightSum = LLONG_MIN;

    for(int i = mid + 1; i <= high; i++)
    {
        sum += A[i];

        if(sum > rightSum)
            rightSum = sum;
    }

    return leftSum + rightSum;
}

// Divide and Conquer: O(n log n)

long long MaxSubarrayDC(int A[], int low, int high)
{
    if(low == high)
        return A[low];

    int mid = low + (high - low) / 2;

    long long left = MaxSubarrayDC(A, low, mid);
    long long right = MaxSubarrayDC(A, mid + 1, high);

    long long cross = MaxCrossingSum(A, low, mid, high);

    return max(left, max(right, cross));
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    if(n <= 0 || n > 1000)
    {
        cout << "Invalid array size";
        return 0;
    }

    int A[1001];

    cout << "Enter array elements:\n";

    for(int i = 0; i < n; i++)
        cin >> A[i];

    cout << "\nBrute Force: "
         << MaxSubarrayBrute(A, n);

    cout << "\nImproved: "
         << MaxSubarrayImproved(A, n);

    cout << "\nDynamic Programming: "
         << MaxSubarrayDP(A, n);

    cout << "\nKadane's Algorithm: "
         << Kadane(A, n);

    cout << "\nDivide and Conquer: "
         << MaxSubarrayDC(A, 0, n - 1);

    return 0;
}