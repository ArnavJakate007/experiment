// Problem 9.3 / 10.4: Kruskal's MST with adjacency list
// Difficulty: Hard

#include <iostream>
#include <vector>
using namespace std;

struct Edge {
    int u, v, w;
};

int parent[100];

// Follow parents up to the group leader
int findGroup(int x) {
    while (parent[x] != x) {
        x = parent[x];
    }
    return x;
}

int main() {
    vector<Edge> graph[100];
    vector<Edge> edges;
    int V, E, u, v, w;
    cin >> V >> E;
    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;
        graph[u].push_back({u, v, w});
        graph[v].push_back({v, u, w});
    }
    for (int i = 0; i < V; i++) {
        for (Edge e : graph[i]) {
            if (e.u < e.v) {
                edges.push_back(e);
            }
        }
    }

    // Bubble sort the edges by weight
    int count = edges.size();
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (edges[j].w > edges[j + 1].w) {
                swap(edges[j], edges[j + 1]);
            }
        }
    }
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }
    int total = 0, used = 0;

    // Join two groups, or skip if already joined
    for (Edge e : edges) {
        if (used == V - 1) {
            break;
        }
        int a = findGroup(e.u);
        int b = findGroup(e.v);
        if (a == b) {
            cout << "Skip " << e.u << "-" << e.v << " (cycle)\n";
            continue;
        }
        parent[a] = b;
        total += e.w;
        used++;
        cout << "Take " << e.u << "-" << e.v << " : " << e.w << endl;
    }
    if (used < V - 1) {
        cout << "Graph is disconnected\n";
    } else {
        cout << "MST cost " << total << endl;
    }
}
