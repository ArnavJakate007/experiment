// Problem 9.5: Graph with adjacency list: BFS and DFS
// Difficulty: Easy

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
vector<int> g[100];
bool seen[100];

// Depth first traversal
void dfs(int u) {
    seen[u] = true;
    cout << u << " ";
    for (int v : g[u]) {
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
        g[u].push_back(v);
        g[v].push_back(u);
    }
    cin >> s;
    for (int i = 0; i < V; i++) {
        cout << i << ":";
        for (int v : g[i]) {
            cout << " " << v;
        }
        cout << endl;
    }
    bool vis[100] = {false};
    queue<int> q;
    q.push(s);
    vis[s] = true;
    cout << "BFS: ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";
        for (int v : g[u]) {
            if (!vis[v]) {
                vis[v] = true;
                q.push(v);
            }
        }
    }
    cout << "\nDFS: ";
    dfs(s);
    cout << endl;
}
