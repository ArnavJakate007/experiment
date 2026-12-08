// Problem 9.4 / 10.5: Dijkstra shortest path with adjacency list
// Difficulty: Hard

#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int to, weight;
};

int parent[100];

// Print the parents first, then this vertex
void printPath(int v) {
    if (parent[v] != -1) {
        printPath(parent[v]);
    }
    cout << v << " ";
}

int main() {
    vector<Edge> graph[100];
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        if (w < 0) {
            cout << "Negative weight not allowed\n";
            return 0;
        }
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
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
        for (Edge e : graph[best]) {
            if (dist[best] + e.weight < dist[e.to]) {
                dist[e.to] = dist[best] + e.weight;
                parent[e.to] = best;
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
}
