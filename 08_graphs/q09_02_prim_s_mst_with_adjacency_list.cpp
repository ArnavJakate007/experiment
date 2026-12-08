// Problem 9.2 / 10.3: Prim's MST with adjacency list
// Difficulty: Hard

#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int to, weight;
};

int main() {
    vector<Edge> graph[100];
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
        graph[v].push_back({u, w});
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
        for (Edge e : graph[best]) {
            if (!visited[e.to] && e.weight < cost[e.to]) {
                cost[e.to] = e.weight;
                parent[e.to] = best;
            }
        }
    }
    cout << "MST cost " << total << endl;
}
