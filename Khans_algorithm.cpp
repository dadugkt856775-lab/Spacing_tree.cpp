#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {

    int V = 6;

    vector<int> adj[V];

    adj[5].push_back(2);
    adj[5].push_back(0);
    adj[4].push_back(0);
    adj[4].push_back(1);
    adj[2].push_back(3);
    adj[3].push_back(1);

    vector<int> indegree(V, 0);

    // Calculate indegree
    for (int i = 0; i < V; i++) {
        for (int v : adj[i]) {
            indegree[v]++;
        }
    }

    queue<int> q;

    // Insert vertices with indegree 0
    for (int i = 0; i < V; i++) {
        if (indegree[i] == 0)
            q.push(i);
    }

    vector<int> result;

    // Topological sorting
    while (!q.empty()) {

        int u = q.front();
        q.pop();

        result.push_back(u);

        for (int v : adj[u]) {

            indegree[v]--;

            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (result.size() != V) {
        cout << "Cycle detected. Topological sorting not possible.";
    }
    else {
        cout << "Topological Order: ";

        for (int x : result)
            cout << x << " ";
    }

    return 0;
}
