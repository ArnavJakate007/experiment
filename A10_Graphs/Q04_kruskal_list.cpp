// Assignment 10, Problem 4: Kruskal's MST with adjacency list

#include <iostream>
using namespace std;

struct Edge {
    int u, v, w;
};

// Adjacency list using arrays:
// adj[u][i] is the i-th neighbour of u, wt[u][i] is that edge's weight
int adj[100][100], wt[100][100], deg[100];
int parent[100];

void addEdge(int u, int v, int w) {
    adj[u][deg[u]] = v;
    wt[u][deg[u]] = w;
    deg[u]++;
}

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
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    // Collect each edge once (only when u < v)
    Edge edges[1000];
    int count = 0;
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < deg[i]; j++) {
            if (i < adj[i][j]) {
                edges[count].u = i;
                edges[count].v = adj[i][j];
                edges[count].w = wt[i][j];
                count++;
            }
        }
    }

    // Bubble sort the edges by weight
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (edges[j].w > edges[j + 1].w) {
                Edge t = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = t;
            }
        }
    }
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }
    int total = 0, used = 0;

    // Join two groups, or skip if already joined
    for (int i = 0; i < count && used < V - 1; i++) {
        int a = findGroup(edges[i].u);
        int b = findGroup(edges[i].v);
        if (a == b) {
            cout << "Skip " << edges[i].u << "-" << edges[i].v << " (cycle)\n";
            continue;
        }
        parent[a] = b;
        total += edges[i].w;
        used++;
        cout << "Take " << edges[i].u << "-" << edges[i].v << " : "
             << edges[i].w << endl;
    }
    if (used < V - 1) {
        cout << "Graph is disconnected\n";
    } else {
        cout << "MST cost " << total << endl;
    }
    return 0;
}
