#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
 
const int N = 8;                      // A=0, B=1, ... H=7
vector<pair<int,int>> adj[N];         // (neighbour, weight)
bool visited[N];
 
void addEdge(int u, int v, int w) {
   adj[u].push_back({v, w});
   adj[v].push_back({u, w});         // undirected graph
}
 
void dfs(int u) {
   visited[u] = true;
   cout << char('A' + u) << " ";
   for (auto e : adj[u])
       if (!visited[e.first])
           dfs(e.first);
}
 
int main() {
   // A=0 B=1 C=2 D=3 E=4 F=5 G=6 H=7
   addEdge(0,1,1);  addEdge(0,3,3);  addEdge(0,2,2);
   addEdge(1,3,5);  addEdge(1,7,12); addEdge(2,3,2);
   addEdge(2,4,4);  addEdge(3,5,1);  addEdge(3,4,1);
   addEdge(4,6,6);  addEdge(6,7,2);
 
   for (int i = 0; i < N; i++) sort(adj[i].begin(), adj[i].end());
 
   cout << "Adjacency List:\n";
   for (int i = 0; i < N; i++) {
       cout << char('A' + i) << " -> ";
       for (auto e : adj[i]) cout << char('A' + e.first) << " ";
       cout << "\n";
   }
 
   cout << "\nDFS Traversal starting from A:\n";
   dfs(0);
   cout << endl;
   return 0;
