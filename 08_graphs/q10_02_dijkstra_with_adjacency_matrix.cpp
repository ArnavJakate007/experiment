// Problem 10.2: Dijkstra with adjacency matrix
// Difficulty: Medium

#include <iostream>
using namespace std;
int g[50][50];

int main() {
    const int INF = 1000000000;
    int V, E, s, t;
    cin >> V >> E;
    while (E--) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w <= 0) {
            cout << "Weights must be positive\n";
            return 0;
        }
        g[u][v] = g[v][u] = w;
    }
    cin >> s >> t;
    int d[50];
    bool done[50] = {false};
    for (int i = 0; i < V; i++) {
        d[i] = INF;
    }
    d[s] = 0;

    // Finalise the closest unvisited vertex, then relax
    for (int k = 0; k < V; k++) {
        int u = -1;
        for (int i = 0; i < V; i++) {
            if (!done[i] && (u < 0 || d[i] < d[u])) {
                u = i;
            }
        }
        if (d[u] == INF) {
            break;
        }
        done[u] = true;
        cout << "Finalise " << u << " at " << d[u] << endl;
        for (int v = 0; v < V; v++) {
            if (g[u][v] && d[u] + g[u][v] < d[v]) {
                d[v] = d[u] + g[u][v];
            }
        }
    }
    if (d[t] == INF) {
        cout << "No path\n";
    } else {
        cout << "Distance " << s << " to " << t << " = " << d[t] << endl;
    }
}
