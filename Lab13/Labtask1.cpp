#include <iostream>
using namespace std;

const int SIZE = 7;

struct node {
    int data;
    node *next;
};

node *chain[SIZE];

void init() {
    for (int i = 0; i < SIZE; i++)
        chain[i] = NULL;
}

int hashKey(int value) {
    return ((value % SIZE) + SIZE) % SIZE;   // also safe for negative values
}

void insert(int value) {
    node *newNode = new node;
    newNode->data = value;
    newNode->next = NULL;

    int key = hashKey(value);
    if (chain[key] == NULL)
        chain[key] = newNode;
    else {
        node *temp = chain[key];
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

// Deletion method for chaining
bool deleteValue(int value) {
    int key = hashKey(value);
    node *curr = chain[key];
    node *prev = NULL;

    while (curr != NULL && curr->data != value) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {                  // value not in the chain
        cout << value << " not found, nothing deleted.\n";
        return false;
    }

    if (prev == NULL)                    // deleting the first node of the chain
        chain[key] = curr->next;
    else                                 // deleting a middle or last node
        prev->next = curr->next;

    delete curr;
    cout << value << " deleted.\n";
    return true;
}

void print() {
    for (int i = 0; i < SIZE; i++) {
        cout << "chain[" << i << "] --> ";
        for (node *temp = chain[i]; temp; temp = temp->next)
            cout << temp->data << " --> ";
        cout << "NULL\n";
    }
}

void freeAll() {
    for (int i = 0; i < SIZE; i++) {
        node *temp = chain[i];
        while (temp) {
            node *next = temp->next;
            delete temp;
            temp = next;
        }
        chain[i] = NULL;
    }
}

int main() {
    init();
    insert(7);
    insert(0);
    insert(3);
    insert(10);
    insert(4);
    insert(5);
    insert(14);

    cout << "Before deletion:\n";
    print();

    deleteValue(7);     // first node of a chain
    deleteValue(14);    // last node of a chain
    deleteValue(3);     // first node of another chain
    deleteValue(99);    // not present

    cout << "\nAfter deletion:\n";
    print();

    freeAll();
    return 0;
}
