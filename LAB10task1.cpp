/*Answers to questions:
1. Worst case swaps for one insertion into a heap of n elements is about
   log2(n). The new value can move from the last level up to the root, and
   the height of the heap is log2(n).
2. Building the heap by n insertions takes O(n log n) in the worst case
   (n insertions, each O(log n)). Heap sort takes O(n log n) as well,
   because it does n removals and each sift-down is O(log n).
*/
#include <iostream>
using namespace std;

class MaxHeap {
private:
    int* arr;
    int size;
    int capacity;

    // swaps two integers. Time complexity: O(1)
    void swapValues(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

public:
    // constructor, creates the dynamic array. Time complexity: O(1)
    MaxHeap(int cap) {
        capacity = cap;
        size = 0;
        arr = new int[capacity];
    }

    // destructor, frees the dynamic array. Time complexity: O(1)
    ~MaxHeap() {
        delete[] arr;
    }

    // Time complexity: O(log n)
    int insert(int value) {
        if (size == capacity) {
            cout << "Heap is full." << endl;
            return 0;
        }

        int swaps = 0;
        int i = size;
        arr[i] = value;
        size++;

        while (i > 0 && arr[i] > arr[(i - 1) / 2]) {
            swapValues(arr[i], arr[(i - 1) / 2]);
            i = (i - 1) / 2;
            swaps++;
        }

        return swaps;
    }

    // prints the heap array. Time complexity: O(n)
    void printHeap() {
        for (int i = 0; i < size; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    // moves the value at index i down until the max heap rule holds
    // for the first n elements of a. time complexity: O(log n)
    void siftDown(int a[], int n, int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < n && a[left] > a[largest]) {
                largest = left;
            }
            if (right < n && a[right] > a[largest]) {
                largest = right;
            }

            if (largest == i) {
                break;
            }

            swapValues(a[i], a[largest]);
            i = largest;
        }
    }

    // sorts the heap contents in ascending order using heap sort
    // It works on a copy so the heap itself stays unchanged
    // time complexity: O(n log n)
    void heapSort() {
        int* temp = new int[size];
        for (int i = 0; i < size; i++) {
            temp[i] = arr[i];
        }

        int n = size;

        // move the biggest value to the end, then fix the heap
        for (int end = n - 1; end > 0; end--) {
            swapValues(temp[0], temp[end]);
            siftDown(temp, end, 0);
        }

        cout << "Sorted output: ";
        for (int i = 0; i < n; i++) {
            cout << temp[i] << " ";
        }
        cout << endl;

        delete[] temp;
    }
};

int main() {
    int values[8] = {25, 40, 15, 60, 35, 10, 70, 50};
    MaxHeap heap(8);

    cout << "Insert\tSwaps\tHeap after insertion" << endl;

    for (int i = 0; i < 8; i++) {
        int swaps = heap.insert(values[i]);
        cout << values[i] << "\t" << swaps << "\t";
        heap.printHeap();
    }

    cout << endl << "Final max heap: ";
    heap.printHeap();

    heap.heapSort();

    return 0;
}