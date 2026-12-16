#include <iostream>
#include <string>
using namespace std;

const int SIZE = 11;

struct Record {
    int id;
    string name;
    Record *next;
};

Record *table[SIZE];

int hashKey(int id) {
    return ((id % SIZE) + SIZE) % SIZE;
}

void insertRecord(int id, const string &name) {
    int key = hashKey(id);
    for (Record *r = table[key]; r; r = r->next)
        if (r->id == id) {
            cout << "ID " << id << " already exists.\n";
            return;
        }
    Record *newRec = new Record{id, name, table[key]};   // insert at head of chain
    table[key] = newRec;
}

// Searching: only one chain is scanned, so average time is O(1)
Record *searchRecord(int id) {
    for (Record *r = table[hashKey(id)]; r; r = r->next)
        if (r->id == id)
            return r;
    return NULL;
}

void searchAndShow(int id) {
    Record *r = searchRecord(id);
    if (r)
        cout << "Found: ID " << r->id << ", Name: " << r->name
             << " (bucket " << hashKey(id) << ")\n";
    else
        cout << "ID " << id << " not found.\n";
}

void freeAll() {
    for (int i = 0; i < SIZE; i++) {
        Record *r = table[i];
        while (r) {
            Record *next = r->next;
            delete r;
            r = next;
        }
        table[i] = NULL;
    }
}

int main() {
    for (int i = 0; i < SIZE; i++)
        table[i] = NULL;

    insertRecord(101, "Ali");
    insertRecord(112, "Sara");     // collides with 101 (same bucket)
    insertRecord(205, "Bilal");
    insertRecord(310, "Zain");
    insertRecord(101, "Duplicate");

    searchAndShow(112);
    searchAndShow(205);
    searchAndShow(999);

    freeAll();
    return 0;
}
