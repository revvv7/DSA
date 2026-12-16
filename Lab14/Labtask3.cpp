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

void bubbleSortList(Node* head) {
    if (head == NULL) return;
    bool swapped;
    Node* last = NULL;               // yahan se aage sorted hai
    do {
        swapped = false;
        Node* cur = head;
        while (cur->next != last) {
            if (cur->data > cur->next->data) {
                int t = cur->data;
                cur->data = cur->next->data;
                cur->next->data = t;
                swapped = true;
            }
            cur = cur->next;
        }
        last = cur;
    } while (swapped);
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
    bubbleSortList(head);
    cout << "After : "; display(head);
    return 0;
}
