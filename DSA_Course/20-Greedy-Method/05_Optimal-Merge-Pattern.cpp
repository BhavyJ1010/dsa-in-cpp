#include<iostream>
#include<queue>
#include<vector>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of files: ";
    cin >> n;

    if(n <= 0 || n > 1000)
    {
        cout << "Invalid number of files";
        return 0;
    }

    priority_queue<long long, vector<long long>,
                   greater<long long>> pq;

    cout << "Enter file sizes:\n";

    for(int i = 0; i < n; i++)
    {
        long long size;
        cin >> size;

        if(size < 0)
        {
            cout << "File sizes cannot be negative";
            return 0;
        }

        pq.push(size);
    }

    long long totalCost = 0;

    while(pq.size() > 1)
    {
        long long first = pq.top();
        pq.pop();

        long long second = pq.top();
        pq.pop();

        long long merged = first + second;

        totalCost += merged;

        pq.push(merged);

        cout << "Merge " << first << " and " << second
             << " -> " << merged << endl;
    }

    cout << "Minimum total merge cost = "
         << totalCost << endl;

    return 0;
}