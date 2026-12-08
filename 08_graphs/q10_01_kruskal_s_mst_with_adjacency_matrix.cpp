// Problem 10.1: Kruskal's MST with adjacency matrix
// Difficulty: Hard

#include <iostream>
using namespace std;
int graph[50][50], parent[50];

// Follow parents up to the group leader
int findGroup(int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

int main() {
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        graph[u][v] = w;
        graph[v][u] = w;
    }
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }
    int total = 0;

    // Find the cheapest edge between two groups
    for (int used = 0; used < V - 1; used++) {
        int a = -1, b = -1, best = 999999;
        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                if (graph[i][j] != 0 && graph[i][j] < best &&
                    findGroup(i) != findGroup(j)) {
                    best = graph[i][j];
                    a = i;
                    b = j;
                }
            }
        }
        if (a == -1) {
            cout << "Graph is disconnected\n";
            return 0;
        }
        parent[findGroup(a)] = findGroup(b);
        total += best;
        cout << a << "-" << b << " : " << best << endl;
    }
    cout << "MST cost " << total << endl;
}
