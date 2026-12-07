#include <iostream>
#include <vector>
#include <string>
using namespace std;
 
struct Plane {
   string name;
   int fuel;         // remaining fuel
   int time;         // time to reach the airport (minutes)
   int passengers;
};
 
// 1 = fuel, 2 = time, 3 = passengers
int criteria = 1;
 
int key(const Plane &p) {
   if (criteria == 1) return p.fuel;
   if (criteria == 2) return p.time;
   return p.passengers;
}
 
// returns true if a must be above b in the heap (a has higher priority)
bool hasPriority(const Plane &a, const Plane &b) {
   return key(a) < key(b);
}
 
vector<Plane> heap;
 
void insertPlane(Plane p) {
   heap.push_back(p);
   int i = heap.size() - 1;
   while (i > 0 && hasPriority(heap[i], heap[(i - 1) / 2])) {
       swap(heap[i], heap[(i - 1) / 2]);
       i = (i - 1) / 2;
   }
}
 
Plane deleteMin() {
   Plane top = heap[0];
   heap[0] = heap.back();
   heap.pop_back();
   int i = 0, n = heap.size();
   while (true) {
       int l = 2 * i + 1, r = 2 * i + 2, best = i;
       if (l < n && hasPriority(heap[l], heap[best])) best = l;
       if (r < n && hasPriority(heap[r], heap[best])) best = r;
       if (best == i) break;
       swap(heap[i], heap[best]);
       i = best;
   }
   return top;
}
 
// prints the tree sideways: right child on top, root on the left
void printTree(int i, int level) {
   if (i >= (int)heap.size()) return;
   printTree(2 * i + 2, level + 1);
   for (int k = 0; k < level; k++) cout << "        ";
   cout << heap[i].name << " (" << key(heap[i]) << ")\n";
   printTree(2 * i + 1, level + 1);
}
 
void run(int c, string title, vector<Plane> planes) {
   criteria = c;
   heap.clear();
   cout << "==================================================\n";
   cout << title << "\n";
   cout << "==================================================\n";
   for (auto p : planes) insertPlane(p);
 
   cout << "Min Heap (tree format):\n";
   printTree(0, 0);
 
   cout << "\nLanding order:\n";
   int n = 1;
   while (!heap.empty()) {
       Plane p = deleteMin();
       cout << n++ << ". " << p.name << "  (Fuel: " << p.fuel
            << ", Time: " << p.time << ", Passengers: " << p.passengers << ")\n";
   }
   cout << "\n";
}
 
int main() {
   vector<Plane> planes = {
       {"PK101", 50, 30, 180},
       {"PK202", 20, 45, 120},
       {"PK303", 80, 10, 250},
       {"PK404", 35, 25,  90},
       {"PK505", 15, 60, 300},
       {"PK606", 60, 15, 150}
   };
 
   run(1, "FUEL PRIORITY (least fuel lands first)", planes);
   run(2, "TIME PRIORITY (least arrival time lands first)", planes);
   run(3, "PASSENGER PRIORITY (fewest passengers lands first)", planes);
   return 0;
}
