#include <bits/stdc++.h>
using namespace std;
vector<int> shortest_path(int n, int src, vector<vector<pair<int, int>>> &adj)
{
    vector<int> dist(n, INT_MAX);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u])
        {
            continue;
        }
        for (auto &edge : adj[u])
        {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v])
            {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
int main()
{
    int n = 5;
    vector<vector<pair<int, int>>> adj(n);
    auto add_edge = [&](int u, int v, int w)
    {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };
    add_edge(0, 1, 2);
    add_edge(0, 2, 4);
    add_edge(1, 2, 1);
    add_edge(1, 3, 7);
    add_edge(2, 4, 3);
    add_edge(3, 4, 1);
    int source_node = 0;
    vector<int> distances = shortest_path(n, source_node, adj);
    cout << "Link State (Dijkstra's) Algorithm Results:" << endl;
    cout << "Shortest distances from source node " << source_node << ":" << endl;
    for (int i = 0; i < n; ++i)
    {
        cout << " Node " << i << ": ";
        if (distances[i] == INT_MAX)
        {
            cout << "INF (Unreachable)" << endl;
        }
        else
        {
            cout << distances[i] << endl;
        }
    }
    return 0;
}