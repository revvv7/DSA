
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
 
const int N = 8;                      // A=0, B=1, ... H=7
vector<pair<int,int>> adj[N];         // (neighbour, weight)
 
void addEdge(int u, int v, int w) {
   adj[u].push_back({v, w});
   adj[v].push_back({u, w});
}
 
void bfs(int start) {
   bool visited[N] = {false};
   queue<int> q;
   visited[start] = true;
   q.push(start);
 
   while (!q.empty()) {
       int u = q.front();
       q.pop();
       cout << char('A' + u) << " ";
       for (auto e : adj[u]) {
           if (!visited[e.first]) {
               visited[e.first] = true;
               q.push(e.first);
           }
       }
   }
}
 
int main() {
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
 
   cout << "\nBFS Traversal starting from A:\n";
   bfs(0);
   cout << endl;
   return 0;
}
