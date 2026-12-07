#include <iostream>
#include <vector>
#include <queue>
using namespace std;
 
const int N = 8;                      // A=0, B=1, ... H=7
vector<pair<int,int>> adj[N];         // (neighbour, weight) - directed
 
void addEdge(int u, int v, int w) {
   adj[u].push_back({v, w});         // only one direction
}
 
int main() {
   // same weights as the undirected graph, now with directions
   addEdge(0,1,1);   // A -> B
   addEdge(1,3,5);   // B -> D
   addEdge(0,3,3);   // A -> D
   addEdge(0,2,2);   // A -> C
   addEdge(3,4,1);   // D -> E
   addEdge(3,5,1);   // D -> F
   addEdge(3,2,2);   // D -> C
   addEdge(4,2,4);   // E -> C
   addEdge(4,6,6);   // E -> G
   addEdge(1,7,12);  // B -> H
   addEdge(7,6,2);   // H -> G
 
   cout << "Adjacency List:\n";
   for (int i = 0; i < N; i++) {
       cout << char('A' + i) << " -> ";
       for (auto e : adj[i]) cout << char('A' + e.first) << "(" << e.second << ") ";
       cout << "\n";
   }
 
   // Step 1: calculate indegree
   int indegree[N] = {0};
   for (int u = 0; u < N; u++)
       for (auto e : adj[u])
           indegree[e.first]++;
 
   cout << "\nIndegrees:\n";
   for (int i = 0; i < N; i++)
       cout << char('A' + i) << " = " << indegree[i] << "\n";
 
   // Step 2: push all vertices with indegree 0
   queue<int> q;
   for (int i = 0; i < N; i++)
       if (indegree[i] == 0) q.push(i);
 
   // Step 3: Kahn's algorithm
   vector<int> order;
   while (!q.empty()) {
       int u = q.front();
       q.pop();
       order.push_back(u);
       for (auto e : adj[u]) {
           indegree[e.first]--;
           if (indegree[e.first] == 0)
               q.push(e.first);
       }
   }
 
   // Step 4: display result and detect cycle
   cout << "\nTopological Order:\n";
   for (int v : order) cout << char('A' + v) << " ";
   cout << "\n";
 
   if (order.size() != N)
       cout << "\nCycle detected in the graph!\n";
   else
       cout << "\nNo cycle detected. The graph is a DAG.\n";
   return 0;
}
