#include <iostream>
using namespace std;

// 1) Optimized Bubble Sort: agar ek pass mein swap nahi hua to array sorted hai, ruk jao
void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;         // best case O(n)
    }
}

// 2) Improved Selection Sort: har pass mein min aur max dono dhoondo (passes aadhe)
void selectionSort(int arr[], int n) {
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        int minIdx = i, maxIdx = i;
        for (int k = i; k <= j; k++) {
            if (arr[k] < arr[minIdx]) minIdx = k;
            if (arr[k] > arr[maxIdx]) maxIdx = k;
        }
        swap(arr[i], arr[minIdx]);
        if (maxIdx == i) maxIdx = minIdx;   // agar max wahi tha jo swap hua
        swap(arr[j], arr[maxIdx]);
    }
}

// 3) Improved Insertion Sort: swap ki jagah shifting (kam assignments)
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 4) Merge Sort (sahi merge ke sath, O(n log n))
void merge(int list[], int first, int mid, int last) {
    int n1 = mid - first + 1, n2 = last - mid;
    int *L = new int[n1], *R = new int[n2];
    for (int i = 0; i < n1; i++) L[i] = list[first + i];
    for (int j = 0; j < n2; j++) R[j] = list[mid + 1 + j];

    int i = 0, j = 0, k = first;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) list[k++] = L[i++];
        else              list[k++] = R[j++];
    }
    while (i < n1) list[k++] = L[i++];
    while (j < n2) list[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int list[], int first, int last) {
    if (first < last) {
        int mid = (first + last) / 2;
        mergeSort(list, first, mid);
        mergeSort(list, mid + 1, last);
        merge(list, first, mid, last);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int a[] = {64, 34, 25, 12, 22, 11, 90};
    int n = 7;

    int b[7], c[7], d[7];
    for (int i = 0; i < n; i++) b[i] = c[i] = d[i] = a[i];

    bubbleSort(a, n);        cout << "Bubble    : "; printArray(a, n);
    selectionSort(b, n);     cout << "Selection : "; printArray(b, n);
    insertionSort(c, n);     cout << "Insertion : "; printArray(c, n);
    mergeSort(d, 0, n - 1);  cout << "Merge     : "; printArray(d, n);
    return 0;
}
