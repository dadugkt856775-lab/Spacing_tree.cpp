#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int main() {

    int V = 5;

    vector<pair<int, int>> adj[V];

    adj[0].push_back({1, 2});
    adj[0].push_back({3, 6});
    adj[1].push_back({0, 2});
    adj[1].push_back({2, 3});
    adj[1].push_back({3, 8});
    adj[1].push_back({4, 5});
    adj[2].push_back({1, 3});
    adj[2].push_back({4, 7});
    adj[3].push_back({0, 6});
    adj[3].push_back({1, 8});
    adj[4].push_back({1, 5});
    adj[4].push_back({2, 7});

    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> visited(V, false);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    key[0] = 0;
    pq.push({0, 0});

    while (!pq.empty()) {

        int u = pq.top().second;
        pq.pop();

        if (visited[u])
            continue;

        visited[u] = true;

        for (auto edge : adj[u]) {

            int v = edge.first;
            int weight = edge.second;

            if (!visited[v] && weight < key[v]) {

                key[v] = weight;
                parent[v] = u;

                pq.push({key[v], v});
            }
        }
    }

    int totalCost = 0;

    cout << "Minimum Spanning Tree:\n";

    for (int i = 1; i < V; i++) {

        if (parent[i] == -1) {
            cout << "Graph is disconnected\n";
            return 0;
        }

        cout << parent[i] << " - "
             << i << " : " << key[i] << endl;

        totalCost += key[i];
    }

    cout << "Total Minimum Cost = " << totalCost;

    return 0;
}
