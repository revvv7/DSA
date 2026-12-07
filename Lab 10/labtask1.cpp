#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

struct Patient {
    int id;
    string name;
    string condition;
    int priority;   // 4 = Critical, 3 = Serious, 2 = Moderate, 1 = Minor
    int arrival;    // arrival order, used when priorities are equal
};

Patient H[MAX];
int heapSize = -1;  // index of the last element (-1 means empty)
int counter = 0;

int parent(int i)     { return (i - 1) / 2; }
int leftChild(int i)  { return (2 * i) + 1; }
int rightChild(int i) { return (2 * i) + 2; }

int getPriority(string condition) {
    if (condition == "Critical") return 4;
    if (condition == "Serious")  return 3;
    if (condition == "Moderate") return 2;
    return 1;
}

// true if patient a should be treated before patient b
bool higher(Patient a, Patient b) {
    if (a.priority != b.priority)
        return a.priority > b.priority;
    return a.arrival < b.arrival;
}

void shiftUp(int i) {
    while (i > 0 && higher(H[i], H[parent(i)])) {
        swap(H[i], H[parent(i)]);
        i = parent(i);
    }
}

void shiftDown(int i) {
    int maxIndex = i;

    int l = leftChild(i);
    if (l <= heapSize && higher(H[l], H[maxIndex]))
        maxIndex = l;

    int r = rightChild(i);
    if (r <= heapSize && higher(H[r], H[maxIndex]))
        maxIndex = r;

    if (i != maxIndex) {
        swap(H[i], H[maxIndex]);
        shiftDown(maxIndex);
    }
}

void registerPatient(int id, string name, string condition) {
    if (heapSize == MAX - 1) {
        cout << "Hospital queue is full!\n";
        return;
    }
    heapSize++;
    H[heapSize] = {id, name, condition, getPriority(condition), counter++};
    shiftUp(heapSize);
    cout << name << " registered (" << condition << ").\n";
}

void treatNextPatient() {
    if (heapSize == -1) {
        cout << "No patients waiting.\n";
        return;
    }
    Patient p = H[0];
    cout << "Treating: " << p.name << " (ID " << p.id << ", " << p.condition << ")\n";
    H[0] = H[heapSize];
    heapSize--;
    shiftDown(0);
}

void peekNext() {
    if (heapSize == -1) {
        cout << "No patients waiting.\n";
        return;
    }
    cout << "Next: " << H[0].name << " (" << H[0].condition << ")\n";
}

void display() {
    if (heapSize == -1) {
        cout << "No patients waiting.\n";
        return;
    }
    cout << "ID\tName\tCondition\n";
    for (int i = 0; i <= heapSize; i++)
        cout << H[i].id << "\t" << H[i].name << "\t" << H[i].condition << endl;
}

int main() {
    registerPatient(1, "Ali",   "Minor");
    registerPatient(2, "Sara",  "Critical");
    registerPatient(3, "Ahmed", "Moderate");
    registerPatient(4, "Hina",  "Critical");
    registerPatient(5, "Usman", "Serious");

    cout << "\n--- Waiting list ---\n";
    display();

    cout << "\n--- Next patient ---\n";
    peekNext();

    cout << "\n--- Treatment order ---\n";
    while (heapSize != -1)
        treatNextPatient();

    return 0;
}
