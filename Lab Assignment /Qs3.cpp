#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;
 
const int N = 8;
vector<pair<int,int>> adj[N];         // (neighbour, weight)
 
void addEdge(int u, int v, int w) {
   adj[u].push_back({v, w});
   adj[v].push_back({u, w});
}
 
void printPath(int v, int parent[]) {
   if (parent[v] == -1) {
       cout << char('A' + v);
       return;
   }
   printPath(parent[v], parent);
   cout << " -> " << char('A' + v);
}
 
void dijkstra(int src) {
   int dist[N], parent[N];
   for (int i = 0; i < N; i++) { dist[i] = INT_MAX; parent[i] = -1; }
 
   // min priority queue of (distance, vertex)
   priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
   dist[src] = 0;
   pq.push({0, src});
 
   while (!pq.empty()) {
       int u = pq.top().second;
       int d = pq.top().first;
       pq.pop();
       if (d > dist[u]) continue;
       for (auto e : adj[u]) {
           int v = e.first, w = e.second;
           if (dist[u] + w < dist[v]) {
               dist[v] = dist[u] + w;
               parent[v] = u;
               pq.push({dist[v], v});
           }
       }
   }
 
   cout << "Vertex\tDistance\tPath\n";
   for (int i = 0; i < N; i++) {
       cout << char('A' + i) << "\t" << dist[i] << "\t\t";
       printPath(i, parent);
       cout << "\n";
   }
}
 
int main() {
   addEdge(0,1,1);  addEdge(0,3,3);  addEdge(0,2,2);
   addEdge(1,3,5);  addEdge(1,7,12); addEdge(2,3,2);
   addEdge(2,4,4);  addEdge(3,5,1);  addEdge(3,4,1);
   addEdge(4,6,6);  addEdge(6,7,2);
 
   cout << "Weighted Adjacency List:\n";
   for (int i = 0; i < N; i++) {
       cout << char('A' + i) << " -> ";
       for (auto e : adj[i]) cout << "(" << char('A' + e.first) << "," << e.second << ") ";
       cout << "\n";
   }
 
   cout << "\nShortest paths from source A:\n";
   dijkstra(0);
   return 0;
}
