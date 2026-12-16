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

void selectionSortList(Node* head) {
    for (Node* i = head; i != NULL && i->next != NULL; i = i->next) {
        Node* minNode = i;
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (j->data < minNode->data)
                minNode = j;
        }
        // data swap
        int t = i->data;
        i->data = minNode->data;
        minNode->data = t;
    }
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
    selectionSortList(head);
    cout << "After : "; display(head);
    return 0;
}
