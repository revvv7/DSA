#include <iostream>
#include <vector>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

    void dfsRec(int u, vector<bool> &visited) {
        visited[u] = true;
        cout << u << " ";
        for (int v : adj[u])
            if (!visited[v])
                dfsRec(v, visited);
    }

public:
    Graph(int vertices) : V(vertices), adj(vertices) {}

    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V) {
            cout << "Invalid edge\n";
            return;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFS(int start) {
        if (start < 0 || start >= V) {
            cout << "Invalid start vertex\n";
            return;
        }
        vector<bool> visited(V, false);
        cout << "DFS: ";
        dfsRec(start, visited);
        cout << "\n";
    }
};

int main() {
    Graph g(7);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);
    g.addEdge(2, 6);

    g.DFS(0);
    return 0;
}
