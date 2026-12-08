// Assignment 10, Problem 3: Prim's MST with adjacency list

#include <iostream>
using namespace std;

// Adjacency list using arrays:
// adj[u][i] is the i-th neighbour of u, wt[u][i] is that edge's weight
int adj[100][100], wt[100][100], deg[100];

void addEdge(int u, int v, int w) {
    adj[u][deg[u]] = v;
    wt[u][deg[u]] = w;
    deg[u]++;
}

int main() {
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    int cost[100], parent[100];
    bool visited[100] = {false};
    for (int i = 0; i < V; i++) {
        cost[i] = 999999;
        parent[i] = -1;
    }
    cost[0] = 0;
    int total = 0;

    // Pick the cheapest vertex not yet in the tree
    for (int round = 0; round < V; round++) {
        int best = -1;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && (best == -1 || cost[i] < cost[best])) {
                best = i;
            }
        }
        if (cost[best] == 999999) {
            cout << "Graph is disconnected\n";
            return 0;
        }
        visited[best] = true;
        total += cost[best];
        if (parent[best] != -1) {
            cout << parent[best] << "-" << best << " : " << cost[best] << endl;
        }
        // Update costs of its neighbours
        for (int i = 0; i < deg[best]; i++) {
            int to = adj[best][i];
            if (!visited[to] && wt[best][i] < cost[to]) {
                cost[to] = wt[best][i];
                parent[to] = best;
            }
        }
    }
    cout << "MST cost " << total << endl;
    return 0;
}
