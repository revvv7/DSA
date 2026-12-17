#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>
#include <climits>
using namespace std;

/*
  NetPath - Computer Network Shortest Path Finder
  C++17, one-file version, no STL containers.
  Data structures: Singly Linked List, BST, Hash Table (chaining),
  Dynamic Stack, Dynamic Queue, and Weighted Graph + Dijkstra.
*/

const int MAX_V = 50;
const int TABLE_SIZE = 10;
const int INF = INT_MAX / 4;
const string DATA_FILE = "network_data.txt";

struct Router {
    string name, ipAddress, location;
};

struct ListNode {
    Router data;
    ListNode* next;
};

struct BSTNode {
    Router data;
    BSTNode* left;
    BSTNode* right;
};

struct HashNode {
    Router data;
    HashNode* next;
};

struct UndoNode {
    char type;              // 'L' = link, 'R' = router
    Router router;
    string a, b;
    int latency;
    UndoNode* next;
};

struct QueueNode {
    string message;
    QueueNode* next;
};

// DS 1: Singly Linked List (master router storage)
ListNode* firstNode = NULL;
ListNode* lastNode = NULL;

// DS 2: Binary Search Tree
BSTNode* bstRoot = NULL;

// DS 3: Hash Table with Separate Chaining
HashNode* hashTable[TABLE_SIZE] = {NULL};

// DS 4: Dynamic Stack for undo
UndoNode* undoTop = NULL;

// DS 5: Dynamic FIFO Queue for activity log
QueueNode* qFront = NULL;
QueueNode* qRear = NULL;

// DS 6: Weighted undirected graph
string labels[MAX_V];
int adj[MAX_V][MAX_V] = {0};
int vertexCount = 0;

// ---------- Utility and input ----------
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return trim(value);
}

int readInt(const string& prompt) {
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra)) return value;
        cout << "Invalid input. Please enter a whole number.\n";
    }
}

bool validField(const string& s) {
    return !s.empty() && s.find('|') == string::npos;
}

int findVertex(const string& name) {
    for (int i = 0; i < vertexCount; i++)
        if (labels[i] == name) return i;
    return -1;
}

// ---------- DS 1: Singly Linked List ----------
bool listSearch(const string& name) {
    ListNode* p = firstNode;
    while (p != NULL) {
        if (p->data.name == name) return true;
        p = p->next;
    }
    return false;
}

void listInsert(const Router& r) {
    ListNode* node = new ListNode;
    node->data = r;
    node->next = NULL;
    if (firstNode == NULL) firstNode = lastNode = node;
    else {
        lastNode->next = node;
        lastNode = node;
    }
}

bool listDelete(const string& name, Router& removed) {
    ListNode* p = firstNode;
    ListNode* previous = NULL;
    while (p != NULL && p->data.name != name) {
        previous = p;
        p = p->next;
    }
    if (p == NULL) return false;
    removed = p->data;
    if (previous == NULL) firstNode = p->next;
    else previous->next = p->next;
    if (p == lastNode) lastNode = previous;
    delete p;
    if (firstNode == NULL) lastNode = NULL;
    return true;
}

// ---------- DS 2: Binary Search Tree ----------
void bstInsertNode(BSTNode*& root, const Router& r) {
    if (root == NULL) {
        root = new BSTNode;
        root->data = r;
        root->left = root->right = NULL;
    } else if (r.name < root->data.name) {
        bstInsertNode(root->left, r);
    } else if (r.name > root->data.name) {
        bstInsertNode(root->right, r);
    }
}

void bstInorder(BSTNode* root) {
    if (root == NULL) return;
    bstInorder(root->left);
    cout << "  " << root->data.name << " | IP: " << root->data.ipAddress
         << " | Location: " << root->data.location << '\n';
    bstInorder(root->right);
}

void deleteBST(BSTNode* root) {
    if (!root) return;
    deleteBST(root->left);
    deleteBST(root->right);
    delete root;
}

void rebuildBST() {
    deleteBST(bstRoot);
    bstRoot = NULL;
    for (ListNode* p = firstNode; p != NULL; p = p->next)
        bstInsertNode(bstRoot, p->data);
}

// ---------- DS 3: Hash Table (Separate Chaining) ----------
int hashKey(const string& name) {
    unsigned int sum = 0;
    for (size_t i = 0; i < name.length(); i++)
        sum += static_cast<unsigned char>(name[i]);
    return static_cast<int>(sum % TABLE_SIZE);
}

void clearHash() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        HashNode* p = hashTable[i];
        while (p != NULL) {
            HashNode* temp = p;
            p = p->next;
            delete temp;
        }
        hashTable[i] = NULL;
    }
}

void hashInsert(const Router& r) {
    int index = hashKey(r.name);
    HashNode* node = new HashNode;
    node->data = r;
    node->next = hashTable[index];
    hashTable[index] = node;
}

bool hashSearch(const string& name, Router& found) {
    int index = hashKey(name);
    HashNode* p = hashTable[index];
    while (p != NULL) {
        if (p->data.name == name) {
            found = p->data;
            return true;
        }
        p = p->next;
    }
    return false;
}

void rebuildHash() {
    clearHash();
    for (ListNode* p = firstNode; p != NULL; p = p->next)
        hashInsert(p->data);
}

// ---------- DS 4: Dynamic Stack ----------
void pushUndo(char type, const Router& r, const string& a,
              const string& b, int latency) {
    UndoNode* node = new UndoNode;
    node->type = type;
    node->router = r;
    node->a = a;
    node->b = b;
    node->latency = latency;
    node->next = undoTop;
    undoTop = node;
}

bool popUndo(UndoNode& item) {
    if (undoTop == NULL) return false;
    UndoNode* temp = undoTop;
    item.type = temp->type;
    item.router = temp->router;
    item.a = temp->a;
    item.b = temp->b;
    item.latency = temp->latency;
    undoTop = undoTop->next;
    delete temp;
    return true;
}

// A second small linked stack reverses the Dijkstra parent route.
struct RouteStackNode {
    int vertex;
    RouteStackNode* next;
};
RouteStackNode* routeTop = NULL;

void pushRoute(int v) {
    RouteStackNode* node = new RouteStackNode;
    node->vertex = v;
    node->next = routeTop;
    routeTop = node;
}

bool popRoute(int& v) {
    if (!routeTop) return false;
    RouteStackNode* temp = routeTop;
    v = temp->vertex;
    routeTop = routeTop->next;
    delete temp;
    return true;
}

void clearRouteStack() {
    int x;
    while (popRoute(x)) {}
}

// ---------- DS 5: Dynamic FIFO Queue ----------
void enqueueLog(const string& message) {
    QueueNode* node = new QueueNode;
    node->message = message;
    node->next = NULL;
    if (qRear == NULL) qFront = qRear = node;
    else {
        qRear->next = node;
        qRear = node;
    }
}

void displayLog() {
    if (qFront == NULL) {
        cout << "Activity log is empty.\n";
        return;
    }
    cout << "\n----- ACTIVITY LOG (oldest first) -----\n";
    QueueNode* p = qFront;
    int count = 1;
    while (p != NULL) {
        cout << count++ << ". " << p->message << '\n';
        p = p->next;
    }
}

// ---------- DS 6: Graph ----------
bool addVertex(const string& name) {
    if (vertexCount >= MAX_V) {
        cout << "Graph capacity reached (maximum 50 routers).\n";
        return false;
    }
    if (findVertex(name) != -1) return false;
    labels[vertexCount] = name;
    for (int i = 0; i < MAX_V; i++) {
        adj[vertexCount][i] = 0;
        adj[i][vertexCount] = 0;
    }
    vertexCount++;
    return true;
}

bool addEdge(const string& a, const string& b, int latency) {
    int u = findVertex(a), v = findVertex(b);
    if (u == -1 || v == -1 || u == v || latency <= 0) return false;
    adj[u][v] = latency;
    adj[v][u] = latency;
    return true;
}

bool removeEdge(const string& a, const string& b, int& oldLatency) {
    int u = findVertex(a), v = findVertex(b);
    if (u == -1 || v == -1 || adj[u][v] <= 0) return false;
    oldLatency = adj[u][v];
    adj[u][v] = adj[v][u] = 0;
    return true;
}

bool hasAnyEdge(int vertex) {
    for (int i = 0; i < vertexCount; i++)
        if (adj[vertex][i] > 0) return true;
    return false;
}

bool removeIsolatedVertex(const string& name) {
    int index = findVertex(name);
    if (index == -1 || hasAnyEdge(index)) return false;
    for (int i = index; i < vertexCount - 1; i++) {
        labels[i] = labels[i + 1];
        for (int j = 0; j < vertexCount; j++)
            adj[i][j] = adj[i + 1][j];
    }
    for (int j = index; j < vertexCount - 1; j++) {
        for (int i = 0; i < vertexCount - 1; i++)
            adj[i][j] = adj[i][j + 1];
    }
    vertexCount--;
    for (int i = 0; i < MAX_V; i++) {
        adj[vertexCount][i] = 0;
        adj[i][vertexCount] = 0;
    }
    labels[vertexCount] = "";
    return true;
}

void displayGraphLinks() {
    cout << "\n----- NETWORK LINKS -----\n";
    bool any = false;
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            if (adj[i][j] > 0) {
                cout << labels[i] << " <-> " << labels[j]
                     << " : " << adj[i][j] << " ms\n";
                any = true;
            }
        }
    }
    if (!any) cout << "No links are currently available.\n";
}

int dijkstra(int src, int dest, int parent[]) {
    int dist[MAX_V];
    bool done[MAX_V];
    for (int i = 0; i < vertexCount; i++) {
        dist[i] = INF;
        done[i] = false;
        parent[i] = -1;
    }
    dist[src] = 0;

    for (int k = 0; k < vertexCount; k++) {
        int u = -1;
        for (int i = 0; i < vertexCount; i++) {
            if (!done[i] && dist[i] != INF &&
                (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1) break;
        done[u] = true;
        if (u == dest) break;

        for (int v = 0; v < vertexCount; v++) {
            if (adj[u][v] > 0 && !done[v] &&
                dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
        }
    }
    return dist[dest];
}

void printRoute(int dest, int parent[]) {
    clearRouteStack();
    int v = dest;
    while (v != -1) {
        pushRoute(v);
        v = parent[v];
    }
    cout << "Route: ";
    int current;
    bool first = true;
    while (popRoute(current)) {
        if (!first) cout << " -> ";
        cout << labels[current];
        first = false;
    }
    cout << '\n';
}

// ---------- File handling ----------
void saveNetwork() {
    ofstream out(DATA_FILE.c_str());
    if (!out) {
        cout << "Error: could not open " << DATA_FILE << " for saving.\n";
        return;
    }
    out << "NETPATH_V1\n";
    for (ListNode* p = firstNode; p != NULL; p = p->next) {
        out << "R|" << p->data.name << "|" << p->data.ipAddress
            << "|" << p->data.location << '\n';
    }
    for (int i = 0; i < vertexCount; i++) {
        for (int j = i + 1; j < vertexCount; j++) {
            if (adj[i][j] > 0)
                out << "L|" << labels[i] << "|" << labels[j]
                    << "|" << adj[i][j] << '\n';
        }
    }
    out.close();
}

void loadNetwork() {
    ifstream in(DATA_FILE.c_str());
    if (!in) {
        cout << "No saved network found. Starting with an empty network.\n";
        return;
    }

    string line;
    if (!getline(in, line) || trim(line) != "NETPATH_V1") {
        cout << "Warning: invalid file header. Starting with an empty network.\n";
        return;
    }

    // Load routers first, then links.
    while (getline(in, line)) {
        if (line.size() < 2 || line[0] != 'R' || line[1] != '|') continue;
        stringstream ss(line);
        string tag, name, ip, location;
        if (getline(ss, tag, '|') && getline(ss, name, '|') &&
            getline(ss, ip, '|') && getline(ss, location)) {
            name = trim(name);
            if (validField(name) && validField(ip) && validField(location) &&
                !listSearch(name) && vertexCount < MAX_V) {
                Router r;
                r.name = name; r.ipAddress = ip; r.location = location;
                listInsert(r);
                addVertex(name);
            } else {
                cout << "Warning: invalid or duplicate router skipped.\n";
            }
        } else {
            cout << "Warning: malformed router record skipped.\n";
        }
    }
    in.clear();
    in.seekg(0);
    getline(in, line); // skip header

    while (getline(in, line)) {
        if (line.size() < 2 || line[0] != 'L' || line[1] != '|') continue;
        stringstream ss(line);
        string tag, a, b, latencyText;
        if (getline(ss, tag, '|') && getline(ss, a, '|') &&
            getline(ss, b, '|') && getline(ss, latencyText)) {
            try {
                size_t used = 0;
                int latency = stoi(trim(latencyText), &used);
                if (used != trim(latencyText).length() || latency <= 0 ||
                    a == b || findVertex(a) == -1 || findVertex(b) == -1 ||
                    adj[findVertex(a)][findVertex(b)] != 0) {
                    cout << "Warning: invalid link record skipped.\n";
                } else {
                    addEdge(a, b, latency);
                }
            } catch (...) {
                cout << "Warning: invalid latency skipped.\n";
            }
        } else {
            cout << "Warning: malformed link record skipped.\n";
        }
    }
    rebuildBST();
    rebuildHash();
    cout << "Network loaded from " << DATA_FILE << ".\n";
}

// ---------- Menu operations ----------
void addRouter() {
    Router r;
    r.name = readText("Router name: ");
    r.ipAddress = readText("IP address: ");
    r.location = readText("Location: ");

    if (!validField(r.name) || !validField(r.ipAddress) ||
        !validField(r.location)) {
        cout << "Fields cannot be empty or contain '|'.\n";
        return;
    }
    Router existing;
    if (hashSearch(r.name, existing)) {
        cout << "A router with this name already exists.\n";
        return;
    }
    if (vertexCount >= MAX_V) {
        cout << "Maximum graph capacity (50) reached.\n";
        return;
    }
    listInsert(r);
    addVertex(r.name);
    bstInsertNode(bstRoot, r);
    hashInsert(r);
    enqueueLog("Added router: " + r.name);
    saveNetwork();
    cout << "Router added successfully.\n";
}

void addLinkMenu() {
    string a = readText("First router: ");
    string b = readText("Second router: ");
    if (a == b) {
        cout << "Self-links are not allowed.\n";
        return;
    }
    Router temp;
    if (!hashSearch(a, temp) || !hashSearch(b, temp)) {
        cout << "Both routers must exist before adding a link.\n";
        return;
    }
    int latency = readInt("Latency in milliseconds (positive): ");
    if (latency <= 0) {
        cout << "Latency must be greater than zero.\n";
        return;
    }
    int u = findVertex(a), v = findVertex(b);
    if (adj[u][v] != 0) {
        cout << "This link already exists. Remove it first to change latency.\n";
        return;
    }
    addEdge(a, b, latency);
    enqueueLog("Added link: " + a + " <-> " + b +
               " (" + to_string(latency) + " ms)");
    saveNetwork();
    cout << "Link added successfully.\n";
}

void listRouters() {
    if (bstRoot == NULL) {
        cout << "No routers are available.\n";
        return;
    }
    cout << "\n----- ROUTERS (A-Z using BST inorder) -----\n";
    bstInorder(bstRoot);
}

void searchRouter() {
    string name = readText("Enter router name to search: ");
    Router found;
    if (hashSearch(name, found)) {
        cout << "Router found:\n"
             << "Name: " << found.name << "\nIP: " << found.ipAddress
             << "\nLocation: " << found.location << '\n';
        enqueueLog("Searched router: " + name + " (found)");
    } else {
        cout << "Router not found.\n";
        enqueueLog("Searched router: " + name + " (not found)");
    }
}

void removeMenu() {
    cout << "\n1. Remove a link\n2. Remove an isolated router\n";
    int choice = readInt("Choose: ");
    if (choice == 1) {
        string a = readText("First router: ");
        string b = readText("Second router: ");
        int oldLatency;
        if (!removeEdge(a, b, oldLatency)) {
            cout << "Link not found.\n";
            return;
        }
        Router empty;
        pushUndo('L', empty, a, b, oldLatency);
        enqueueLog("Removed link: " + a + " <-> " + b);
        saveNetwork();
        cout << "Link removed. You can restore it using Undo.\n";
    } else if (choice == 2) {
        string name = readText("Router name: ");
        int index = findVertex(name);
        if (index == -1 || hasAnyEdge(index)) {
            cout << "Router does not exist or still has links. Remove its links first.\n";
            return;
        }
        Router removed;
        if (!listDelete(name, removed) || !removeIsolatedVertex(name)) {
            cout << "Router could not be removed.\n";
            return;
        }
        pushUndo('R', removed, "", "", 0);
        rebuildBST();
        rebuildHash();
        enqueueLog("Removed isolated router: " + name);
        saveNetwork();
        cout << "Isolated router removed. You can restore it using Undo.\n";
    } else {
        cout << "Invalid choice.\n";
    }
}

void undoRemoval() {
    UndoNode item;
    if (!popUndo(item)) {
        cout << "Nothing is available to undo.\n";
        return;
    }
    if (item.type == 'L') {
        if (addEdge(item.a, item.b, item.latency)) {
            cout << "Restored link: " << item.a << " <-> " << item.b
                 << " (" << item.latency << " ms)\n";
            enqueueLog("Undo: restored link " + item.a + " <-> " + item.b);
        } else {
            cout << "Could not restore link. Check that both routers still exist.\n";
        }
    } else if (item.type == 'R') {
        if (vertexCount < MAX_V && !listSearch(item.router.name)) {
            listInsert(item.router);
            addVertex(item.router.name);
            rebuildBST();
            rebuildHash();
            cout << "Restored router: " << item.router.name << '\n';
            enqueueLog("Undo: restored router " + item.router.name);
        } else {
            cout << "Could not restore router.\n";
        }
    }
    saveNetwork();
}

void shortestPathMenu() {
    string source = readText("Source router: ");
    string destination = readText("Destination router: ");
    int src = findVertex(source), dest = findVertex(destination);
    if (src == -1 || dest == -1) {
        cout << "Source or destination router does not exist.\n";
        return;
    }
    int parent[MAX_V];
    int total = dijkstra(src, dest, parent);
    if (total == INF) {
        cout << "No route exists between " << source << " and "
             << destination << ".\n";
        enqueueLog("Shortest path " + source + " -> " + destination +
                   ": no route exists");
        return;
    }
    cout << "\nShortest path found:\n";
    printRoute(dest, parent);
    int hops = 0;
    int v = dest;
    while (parent[v] != -1) {
        hops++;
        v = parent[v];
    }
    cout << "Total latency: " << total << " ms\n";
    cout << "Number of hops: " << hops << '\n';
    enqueueLog("Shortest path " + source + " -> " + destination +
               ": " + to_string(total) + " ms, " +
               to_string(hops) + " hops");
}

void showMenu() {
    cout << "\n========== NETPATH ==========\n"
         << "1. Add Router\n"
         << "2. Add Link\n"
         << "3. Display Routers (A-Z)\n"
         << "4. Search Router\n"
         << "5. Remove Link / Isolated Router\n"
         << "6. Undo Last Removal\n"
         << "7. Find Shortest Path\n"
         << "8. View Activity Log\n"
         << "9. Display Network Links\n"
         << "0. Save and Exit\n"
         << "=============================\n";
}

void cleanup() {
    while (firstNode) {
        ListNode* temp = firstNode;
        firstNode = firstNode->next;
        delete temp;
    }
    lastNode = NULL;
    deleteBST(bstRoot);
    bstRoot = NULL;
    clearHash();
    while (undoTop) {
        UndoNode* temp = undoTop;
        undoTop = undoTop->next;
        delete temp;
    }
    while (qFront) {
        QueueNode* temp = qFront;
        qFront = qFront->next;
        delete temp;
    }
    qRear = NULL;
    clearRouteStack();
}

int main() {
    cout << "========================================\n"
         << "  NetPath - Computer Network Route Finder\n"
         << "========================================\n";
    loadNetwork();

    while (true) {
        showMenu();
        int choice = readInt("Enter option: ");
        switch (choice) {
            case 1: addRouter(); break;
            case 2: addLinkMenu(); break;
            case 3: listRouters(); break;
            case 4: searchRouter(); break;
            case 5: removeMenu(); break;
            case 6: undoRemoval(); break;
            case 7: shortestPathMenu(); break;
            case 8: displayLog(); break;
            case 9: displayGraphLinks(); break;
            case 0:
                saveNetwork();
                cout << "Network saved. Exiting NetPath. Goodbye!\n";
                cleanup();
                return 0;
            default:
                cout << "Please select a valid menu option (0-9).\n";
        }
    }
