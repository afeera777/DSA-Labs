/*Answers to questions:
7. The average is pulled up by one extreme value, the median is not.
   At arrival 6 the waits are 15, 20, 30, 45, 60, 90. The average is
   260 / 6 = 43.3 minutes, which is above 35 and would raise an alert
   mostly because of the 90 minute patient. The median is
   (30 + 45) / 2 = 37.5, which is also above 35, but it is decided by the
   middle two patients, so it shows what a typical patient is waiting.
   One extreme case moves the average much more than the median.
8. If the sizes differ by two or more, the two roots are no longer the
   middle of the data. The max heap root would not be the true lower
   middle value, so getMedian() would return a wrong answer.
9. Sorting again after every arrival costs about O(n log n) each time, so
   about O(n^2 log n) for n patients. The two heaps cost O(log n) per
   arrival, so O(n log n) in total, and each median lookup is O(1).
*/

#include <iostream>
using namespace std;

class Heap {
private:
    int* arr;
    int size;
    int capacity;
    bool isMax;   // true = max heap, false = min heap

    // returns true if value a should be above value b in this heap.
    // Time complexity: O(1)
    bool higher(int a, int b) {
        if (isMax) {
            return a > b;
        }
        return a < b;
    }

    // swaps two integers. Time complexity: O(1)
    void swapValues(int& a, int& b) {
        int temp = a;
        a = b;
        b = temp;
    }

public:
    // constructor. Time complexity: O(1)
    Heap(int cap, bool maxHeap) {
        capacity = cap;
        size = 0;
        isMax = maxHeap;
        arr = new int[capacity];
    }

    // destructor. Time complexity: O(1)
    ~Heap() {
        delete[] arr;
    }

    // returns the number of elements. Time complexity: O(1)
    int getSize() {
        return size;
    }

    // returns the root value. Time complexity: O(1)
    int top() {
        return arr[0];
    }

    // adds a value at the end and sifts it up. Time complexity: O(log n)
    void push(int value) {
        if (size == capacity) {
            cout << "Heap is full." << endl;
            return;
        }

        int i = size;
        arr[i] = value;
        size++;

        while (i > 0 && higher(arr[i], arr[(i - 1) / 2])) {
            swapValues(arr[i], arr[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }

    // removes and returns the root, then sifts down. Time complexity: O(log n)
    int pop() {
        int root = arr[0];
        size--;
        arr[0] = arr[size];

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;

            if (left < size && higher(arr[left], arr[best])) {
                best = left;
            }
            if (right < size && higher(arr[right], arr[best])) {
                best = right;
            }

            if (best == i) {
                break;
            }

            swapValues(arr[i], arr[best]);
            i = best;
        }

        return root;
    }
};

// puts the new wait in the correct heap and then balances the sizes so
// they differ by at most one (max heap keeps the extra element).
// Time complexity: O(log n)
void addWait(Heap& maxH, Heap& minH, int x) {
    if (maxH.getSize() == 0 || x <= maxH.top()) {
        maxH.push(x);
    } else {
        minH.push(x);
    }

    if (maxH.getSize() > minH.getSize() + 1) {
        minH.push(maxH.pop());
    } else if (minH.getSize() > maxH.getSize()) {
        maxH.push(minH.pop());
    }
}

// returns the median of all waits so far. Time complexity: O(1)
double getMedian(Heap& maxH, Heap& minH) {
    if (maxH.getSize() > minH.getSize()) {
        return maxH.top();
    }
    return (maxH.top() + minH.top()) / 2.0;
}

int main() {
    int waits[8] = {45, 20, 60, 15, 30, 90, 10, 55};
    int threshold = 35;

    Heap maxH(8, true);
    Heap minH(8, false);

    cout << "Arrival\tWait\tMax root\tMin root\tMedian\tStatus" << endl;

    for (int i = 0; i < 8; i++) {
        addWait(maxH, minH, waits[i]);

        double median = getMedian(maxH, minH);

        cout << i + 1 << "\t" << waits[i] << "\t" << maxH.top() << "\t\t";

        if (minH.getSize() == 0) {
            cout << "none";
        } else {
            cout << minH.top();
        }

        cout << "\t\t" << median << "\t";

        if (median > threshold) {
            cout << "ALERT: call extra staff" << endl;
        } else {
            cout << "Normal" << endl;
        }
    }

    return 0;
}