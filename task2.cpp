#include <iostream>
#include <vector>
#include <queue>
using namespace std;

vector<int> adj[100];
bool visited[100];

// BFS Traversal
void BFS(int start, int n) {
    for (int i = 0; i < n; i++)
        visited[i] = false;

    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "BFS: ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int i = 0; i < adj[node].size(); i++) {
            int next = adj[node][i];

            if (!visited[next]) {
                visited[next] = true;
                q.push(next);
            }
        }
    }
    cout << endl;
}

// DFS Traversal
void DFS(int node) {
    visited[node] = true;
    cout << node << " ";

    for (int i = 0; i < adj[node].size(); i++) {
        int next = adj[node][i];

        if (!visited[next])
            DFS(next);
    }
}

// Cycle Detection using DFS
bool hasCycle(int node, int parent) {
    visited[node] = true;

    for (int i = 0; i < adj[node].size(); i++) {
        int next = adj[node][i];

        if (!visited[next]) {
            if (hasCycle(next, node))
                return true;
        }
        else if (next != parent)
            return true;
    }

    return false;
}

int main() {
    int n, e, u, v, start;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges:\n";

    for (int i = 0; i < e; i++) {
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Display Adjacency List
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < n; i++) {
        cout << i << " -> ";

        for (int j = 0; j < adj[i].size(); j++)
            cout << adj[i][j] << " ";

        cout << endl;
    }

    cout << "\nEnter starting vertex: ";
    cin >> start;

    // BFS
    BFS(start, n);

    // DFS
    for (int i = 0; i < n; i++)
        visited[i] = false;

    cout << "DFS: ";
    DFS(start);
    cout << endl;

    // Cycle Detection
    for (int i = 0; i < n; i++)
        visited[i] = false;

    bool cycle = false;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            if (hasCycle(i, -1)) {
                cycle = true;
                break;
            }
        }
    }

    if (cycle)
        cout << "\nCycle Detected in Graph";
    else
        cout << "\nNo Cycle Found in Graph";

    return 0;
}
