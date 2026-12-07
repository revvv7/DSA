#include <iostream>
using namespace std;
#define SIZE 10
// Stack made with an array
class Stack
{
int arr[SIZE];
int topIndex;
public:
Stack()
{
topIndex = -1; // -1 means stack is empty
}
bool isEmpty()
{
return topIndex == -1;
}
bool isFull()
{
return topIndex == SIZE - 1;
}
void push(int x)
{
if (isFull()){
cout << "Stack is full" << endl;
return;
}
topIndex++;
arr[topIndex] = x;
}
int pop()
{
if (isEmpty())
{
cout << "Stack is empty" << endl;
return -1;
}
int x = arr[topIndex];
topIndex--;
return x;
}
int top()
{
if (isEmpty())
{
cout << "Stack is empty" << endl;
return -1;
}
return arr[topIndex];
}
// prints from bottom to top
void display()
{cout << "[ ";
for (int i = 0; i <= topIndex; i++)
{
cout << arr[i] << " ";
}
cout << "]";
}
};
// Queue made with two stacks
class MyQueue
{
Stack s1, s2;
public:
// new elements always go into s1
void enqueue(int x)
{
if (s1.isFull())
{
cout << "Queue is full" << endl;
return;
}
s1.push(x);
}
// if s2 is empty, move everything from s1 to s2
// this reverses the order, so the oldest element comes on top of s2
int dequeue()
{
if (isEmpty())
{
cout << "Queue is empty" << endl;return -1;
}
if (s2.isEmpty())
{
while (!s1.isEmpty())
{
s2.push(s1.pop());
}
}
return s2.pop();
}
int front()
{
if (isEmpty())
{
cout << "Queue is empty" << endl;
return -1;
}
if (s2.isEmpty())
{
while (!s1.isEmpty())
{
s2.push(s1.pop());
}
}
return s2.top();
}
bool isEmpty()
{
return s1.isEmpty() && s2.isEmpty();}
// show the state of both stacks (bottom -> top)
void show()
{
cout << " s1 = ";
s1.display();
cout << " s2 = ";
s2.display();
cout << endl;
}
};
int main()
{
MyQueue q;
cout << "enqueue(15)" << endl;
q.enqueue(15);
q.show();
cout << "enqueue(25)" << endl;
q.enqueue(25);
q.show();
cout << "enqueue(35)" << endl;
q.enqueue(35);
q.show();
cout << "dequeue()" << endl;
cout << " removed: " << q.dequeue() << endl;
q.show();
cout << "enqueue(45)" << endl;
q.enqueue(45);
q.show();
cout << "front()" << endl;cout << " front is: " << q.front() << endl;
q.show();
cout << "dequeue()" << endl;
cout << " removed: " << q.dequeue() << endl;
q.show();
return 0;
}
