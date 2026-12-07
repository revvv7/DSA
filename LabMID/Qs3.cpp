#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
};

// insert a value at the end of the list
Node *insertAtEnd(Node *head, int value)
{
    Node *newNode = new Node;
    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL)
    {
        return newNode; // list was empty
    }

    Node *temp = head;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

// print the list (do not use this on a list with a cycle)
void display(Node *head)
{
    Node *temp = head;
    while (temp != NULL)
    {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

// Finds the middle node using slow and fast pointers (no counting).
// For an EVEN number of nodes this returns the SECOND middle node.
Node *findMiddle(Node *head)
{
    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;       // slow moves 1 step
        fast = fast->next->next; // fast moves 2 steps
    }
    return slow; // NULL if list is empty
}

// same as findMiddle but prints slow and fast after each loop
void traceMiddle(Node *head)
{
    if (head == NULL)
    {
        cout << "List is empty" << endl;
        return;
    }

    Node *slow = head;
    Node *fast = head;
    int count = 0;

    cout << "Start       : slow = " << slow->data
         << ", fast = " << fast->data << endl;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;
        count++;

        cout << "Iteration " << count << " : slow = " << slow->data << ", fast = ";
        if (fast == NULL)
        {
            cout << "NULL" << endl;
        }
        else
        {
            cout << fast->data << endl;
        }
    }

    cout << "Loop stops because fast->next is NULL" << endl;
    cout << "Middle node = " << slow->data << endl;
}

// Floyd's cycle detection
bool hasCycle(Node *head)
{
    Node *slow = head;
    Node *fast = head;

    while (fast != NULL && fast->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            return true; // they met, so there is a cycle
        }
    }
    return false; // fast reached NULL, no cycle
}

int main()
{
    // Part A: middle node
    Node *head = NULL;
    for (int i = 10; i <= 70; i = i + 10)
    {
        head = insertAtEnd(head, i);
    }

    cout << "List: ";
    display(head);
    cout << endl;

    cout << "Trace of slow and fast pointers:" << endl;
    traceMiddle(head);
    cout << endl;

    // list with even number of nodes
    Node *evenList = NULL;
    for (int i = 10; i <= 60; i = i + 10)
    {
        evenList = insertAtEnd(evenList, i);
    }

    cout << "Even list: ";
    display(evenList);
    cout << "For even nodes, my function returns the SECOND middle node." << endl;
    cout << "Middle of even list = " << findMiddle(evenList)->data << endl;
    cout << endl;

    // Part B: cycle detection
    cout << "Normal list: ";
    display(head);
    if (hasCycle(head))
    {
        cout << "Cycle found" << endl;
    }
    else
    {
        cout << "No cycle" << endl;
    }
    cout << endl;

    // make a list 1 -> 2 -> 3 -> 4 -> 5 and link the last node back to node 3
    Node *cyclic = NULL;
    for (int i = 1; i <= 5; i++)
    {
        cyclic = insertAtEnd(cyclic, i);
    }

    Node *last = cyclic;
    while (last->next != NULL)
    {
        last = last->next;
    }
    last->next = cyclic->next->next; // node 5 points to node 3

    cout << "Cyclic list: 1 -> 2 -> 3 -> 4 -> 5 -> (back to 3)" << endl;
    if (hasCycle(cyclic))
    {
        cout << "Cycle found" << endl;
    }
    else
    {
        cout << "No cycle" << endl;
    }

    return 0;
}
