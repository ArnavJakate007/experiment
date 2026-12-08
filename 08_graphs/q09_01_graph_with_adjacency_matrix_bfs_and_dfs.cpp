// Problem 9.1: Graph with adjacency matrix: BFS and DFS
// Difficulty: Medium

#include <iostream>
#include <queue>
using namespace std;
int g[50][50], V, E;
bool seen[50];

// Depth first: recurse into each unvisited neighbour
void dfs(int u) {
    seen[u] = true;
    cout << u << " ";
    for (int v = 0; v < V; v++) {
        if (g[u][v] && !seen[v]) {
            dfs(v);
        }
    }
}

// Breadth first: mark when pushed into the queue
void bfs(int s) {
    bool vis[50] = {false};
    queue<int> q;
    q.push(s);
    vis[s] = true;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v = 0; v < V; v++) {
            if (g[u][v] && !vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
    }
}

int main() {
    cin >> V >> E;
    while (E--) {
        int u, v;
        cin >> u >> v;
        g[u][v] = g[v][u] = 1;
    }
    int s;
    cin >> s;
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cout << g[i][j] << " ";
        }
        cout << endl;
    }
    cout << "BFS: ";
    bfs(s);
    cout << "\nDFS: ";
    dfs(s);
    cout << endl;
}
