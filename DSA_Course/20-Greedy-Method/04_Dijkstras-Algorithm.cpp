#include<iostream>
#include<climits>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of vertices: ";
    cin >> n;

    if(n <= 0 || n > 100)
    {
        cout << "Invalid number of vertices";
        return 0;
    }

    int cost[101][101];
    bool selected[101] = {false};
    long long dist[101];

    cout << "Enter adjacency matrix (0 for no edge, diagonal 0):\n";

    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            cin >> cost[i][j];

            if(cost[i][j] < 0)
            {
                cout << "Dijkstra cannot be used with negative edge weights";
                return 0;
            }
        }
    }

    int source;

    cout << "Enter source vertex: ";
    cin >> source;

    if(source < 1 || source > n)
    {
        cout << "Invalid source vertex";
        return 0;
    }

    // Initialize distance array.

    for(int i = 1; i <= n; i++)
    {
        if(i == source)
            dist[i] = 0;

        else if(cost[source][i] != 0)
            dist[i] = cost[source][i];

        else
            dist[i] = LLONG_MAX;
    }

    // Select the minimum-distance unvisited vertex
    // and relax its adjacent edges.

    for(int count = 1; count <= n; count++)
    {
        long long min = LLONG_MAX;
        int u = -1;

        for(int i = 1; i <= n; i++)
        {
            if(!selected[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        // Remaining vertices are unreachable.

        if(u == -1)
            break;

        selected[u] = true;

        for(int v = 1; v <= n; v++)
        {
            if(!selected[v] && cost[u][v] > 0 &&
               dist[u] != LLONG_MAX)
            {
                long long newDist = dist[u] + cost[u][v];

                if(newDist < dist[v])
                    dist[v] = newDist;
            }
        }
    }

    cout << "Shortest distances from vertex "
         << source << ":\n";

    for(int i = 1; i <= n; i++)
    {
        cout << source << " to " << i << " = ";

        if(dist[i] == LLONG_MAX)
            cout << "Unreachable";

        else
            cout << dist[i];

        cout << endl;
    }

    return 0;
}