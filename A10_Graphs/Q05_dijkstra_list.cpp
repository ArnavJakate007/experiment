// Assignment 10, Problem 5: Dijkstra shortest path with adjacency list

#include <iostream>
using namespace std;

// Adjacency list using arrays:
// adj[u][i] is the i-th neighbour of u, wt[u][i] is that edge's weight
int adj[100][100], wt[100][100], deg[100];
int parent[100];

void addEdge(int u, int v, int w) {
    adj[u][deg[u]] = v;
    wt[u][deg[u]] = w;
    deg[u]++;
}

// Print the parents first, then this vertex
void printPath(int v) {
    if (parent[v] != -1) {
        printPath(parent[v]);
    }
    cout << v << " ";
}

int main() {
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        if (w < 0) {
            cout << "Negative weight not allowed\n";
            return 0;
        }
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    int source, target;
    cin >> source >> target;
    int dist[100];
    bool visited[100] = {false};
    for (int i = 0; i < V; i++) {
        dist[i] = 999999;
        parent[i] = -1;
    }
    dist[source] = 0;

    // Pick the closest unvisited vertex
    for (int round = 0; round < V; round++) {
        int best = -1;
        for (int i = 0; i < V; i++) {
            if (!visited[i] && (best == -1 || dist[i] < dist[best])) {
                best = i;
            }
        }
        if (dist[best] == 999999) {
            break;
        }
        visited[best] = true;
        // Relax every edge going out of best
        for (int i = 0; i < deg[best]; i++) {
            int to = adj[best][i];
            if (dist[best] + wt[best][i] < dist[to]) {
                dist[to] = dist[best] + wt[best][i];
                parent[to] = best;
            }
        }
    }
    if (dist[target] == 999999) {
        cout << "No path\n";
        return 0;
    }
    cout << "Distance " << dist[target] << "\nPath: ";
    printPath(target);
    cout << endl;
    return 0;
}
