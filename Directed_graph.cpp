#include <iostream>
#include <vector>
using namespace std;

bool dfs(int node, vector<int> adj[],
         vector<bool>& visited,
         vector<bool>& path) {

    visited[node] = true;
    path[node] = true;

    for (int next : adj[node]) {

        if (!visited[next]) {
            if (dfs(next, adj, visited, path))
                return true;
        }
        else if (path[next]) {
            return true;
        }
    }

    path[node] = false;
    return false;
}

int main() {

    int V = 4;

    vector<int> adj[V];

    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(3);
    adj[3].push_back(1);

    vector<bool> visited(V, false);
    vector<bool> path(V, false);

    bool cycle = false;

    for (int i = 0; i < V; i++) {

        if (!visited[i]) {

            if (dfs(i, adj, visited, path)) {
                cycle = true;
                break;
            }
        }
    }

    if (cycle)
        cout << "Cycle Detected in Graph";
    else
        cout << "No Cycle Found";

    return 0;
}
