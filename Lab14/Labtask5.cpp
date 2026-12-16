#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

void insertEnd(Node*& head, int val) {
    Node* newNode = new Node{val, NULL};
    if (head == NULL) { head = newNode; return; }
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
}

// sorted list mein node ko sahi jagah par insert karo
void sortedInsert(Node*& sorted, Node* newNode) {
    if (sorted == NULL || sorted->data >= newNode->data) {
        newNode->next = sorted;
        sorted = newNode;
    } else {
        Node* cur = sorted;
        while (cur->next != NULL && cur->next->data < newNode->data)
            cur = cur->next;
        newNode->next = cur->next;
        cur->next = newNode;
    }
}

void insertionSortList(Node*& head) {
    Node* sorted = NULL;
    Node* cur = head;
    while (cur != NULL) {
        Node* next = cur->next;      // next pehle save kar lo
        sortedInsert(sorted, cur);
        cur = next;
    }
    head = sorted;
}

void display(Node* head) {
    while (head != NULL) {
        cout << head->data << " -> ";
        head = head->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = NULL;
    int arr[] = {40, 10, 30, 20, 50, 5};
    for (int x : arr) insertEnd(head, x);

    cout << "Before: "; display(head);
    insertionSortList(head);
    cout << "After : "; display(head);
    return 0;
}
