#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>
using namespace std;

class Graph {
    struct Edge { int to; int weight; };
    vector<string> names;
    vector<vector<Edge>> adj;

    int indexOf(const string &name) const {
        for (size_t i = 0; i < names.size(); i++)
            if (names[i] == name) return (int)i;
        return -1;
    }

    void dfsRec(int u, vector<bool> &visited) const {
        visited[u] = true;
        cout << names[u] << " ";
        for (const Edge &e : adj[u])
            if (!visited[e.to]) dfsRec(e.to, visited);
    }

public:
    void addPlace(const string &name) {
        if (indexOf(name) != -1) { cout << name << " already exists.\n"; return; }
        names.push_back(name);
        adj.push_back({});
    }

    void addRoute(const string &a, const string &b, int weight) {
        int u = indexOf(a), v = indexOf(b);
        if (u == -1 || v == -1) { cout << "Both places must exist first.\n"; return; }
        if (weight <= 0)        { cout << "Weight must be positive.\n"; return; }
        adj[u].push_back({v, weight});
        adj[v].push_back({u, weight});
    }

    void display() const {
        for (size_t i = 0; i < names.size(); i++) {
            cout << names[i] << " -> ";
            for (const Edge &e : adj[i])
                cout << names[e.to] << "(" << e.weight << ") ";
            cout << "\n";
        }
    }

    void DFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) { cout << "Place not found.\n"; return; }
        vector<bool> visited(names.size(), false);
        cout << "DFS: ";
        dfsRec(s, visited);
        cout << "\n";
    }

    void BFS(const string &start) const {
        int s = indexOf(start);
        if (s == -1) { cout << "Place not found.\n"; return; }
        vector<bool> visited(names.size(), false);
        queue<int> q;
        visited[s] = true;
        q.push(s);
        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front(); q.pop();
            cout << names[u] << " ";
            for (const Edge &e : adj[u])
                if (!visited[e.to]) { visited[e.to] = true; q.push(e.to); }
        }
        cout << "\n";
    }

    void shortestPath(const string &from, const string &to) const {
        int s = indexOf(from), t = indexOf(to);
        if (s == -1 || t == -1) { cout << "Place not found.\n"; return; }

        const int INF = numeric_limits<int>::max();
        int n = (int)names.size();
        vector<int> dist(n, INF), prev(n, -1);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

        dist[s] = 0;
        pq.push({0, s});
        while (!pq.empty()) {
            auto [d, u] = pq.top(); pq.pop();
            if (d > dist[u]) continue;
            for (const Edge &e : adj[u]) {
                if (dist[u] + e.weight < dist[e.to]) {
                    dist[e.to] = dist[u] + e.weight;
                    prev[e.to] = u;
                    pq.push({dist[e.to], e.to});
                }
            }
        }

        if (dist[t] == INF) { cout << "No route from " << from << " to " << to << ".\n"; return; }

        vector<int> path;
        for (int v = t; v != -1; v = prev[v]) path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest path (" << dist[t] << "): ";
        for (size_t i = 0; i < path.size(); i++)
            cout << names[path[i]] << (i + 1 < path.size() ? " -> " : "\n");
    }
};

int main() {
    Graph g;
    for (const char *c : {"Islamabad", "Rawalpindi", "Lahore", "Peshawar", "Multan", "Karachi"})
        g.addPlace(c);

    g.addRoute("Islamabad", "Rawalpindi", 15);
    g.addRoute("Islamabad", "Peshawar", 180);
    g.addRoute("Rawalpindi", "Lahore", 370);
    g.addRoute("Islamabad", "Lahore", 380);
    g.addRoute("Lahore", "Multan", 340);
    g.addRoute("Multan", "Karachi", 890);

    g.display();
    g.DFS("Islamabad");
    g.BFS("Islamabad");
    g.shortestPath("Peshawar", "Karachi");
    g.shortestPath("Islamabad", "Lahore");
    return 0;
}
