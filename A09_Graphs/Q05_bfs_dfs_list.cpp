// Assignment 9, Problem 5: Graph with adjacency list: BFS and DFS

#include <iostream>
using namespace std;

// Adjacency list using arrays: adj[u][i] is the i-th neighbour of u
int adj[100][100], deg[100];
bool seen[100];

// Depth first traversal
void dfs(int u) {
    seen[u] = true;
    cout << u << " ";
    for (int i = 0; i < deg[u]; i++) {
        int v = adj[u][i];
        if (!seen[v]) {
            dfs(v);
        }
    }
}

int main() {
    int V, E, s;
    cin >> V >> E;
    while (E--) {
        int u, v;
        cin >> u >> v;
        adj[u][deg[u]++] = v;
        adj[v][deg[v]++] = u;
    }
    cin >> s;
    for (int i = 0; i < V; i++) {
        cout << i << ":";
        for (int j = 0; j < deg[i]; j++) {
            cout << " " << adj[i][j];
        }
        cout << endl;
    }

    // Breadth first traversal using an array queue
    bool vis[100] = {false};
    int q[100], front = 0, rear = 0;
    q[rear++] = s;
    vis[s] = true;
    cout << "BFS: ";
    while (front < rear) {
        int u = q[front++];
        cout << u << " ";
        for (int i = 0; i < deg[u]; i++) {
            int v = adj[u][i];
            if (!vis[v]) {
                vis[v] = true;
                q[rear++] = v;
            }
        }
    }
    cout << "\nDFS: ";
    dfs(s);
    cout << endl;
    return 0;
}
