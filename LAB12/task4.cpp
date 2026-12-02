
#include <iostream>
using namespace std;

// External assistance: ChatGPT for implementation guidance.

int comparisons = 0;
int arraySize = 0;

void exchange(int &a, int &b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArray(int arr[], int n, int pivotIndex = -1) {
    for (int i = 0; i < n; i++) {
        if (i == pivotIndex) {
            cout << "[" << arr[i] << "] ";
        } else {
            cout << arr[i] << " ";
        }
    }
    cout << endl;
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        comparisons++;

        if (arr[j] <= pivot) {
            i++;
            exchange(arr[i], arr[j]);
        }
    }

    exchange(arr[i + 1], arr[high]);

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);

        cout << "Array after partition: ";
        printArray(arr, arraySize, p);

        cout << "Pivot value: " << arr[p] << endl;
        cout << "Pivot index: " << p << endl;

        cout << "Left range: "
             << low << " to " << p - 1 << endl;

        cout << "Right range: "
             << p + 1 << " to " << high << endl;

        cout << endl;

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

void runTest(int arr[], int n) {
    comparisons = 0;
    arraySize = n;

    cout << "Original array: ";
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    cout << "Sorted array: ";
    printArray(arr, n);

    cout << "Total comparisons: "
         << comparisons << endl;
}

int main() {
    int arr1[] = {6, 2, 4, 5, 3};
    int arr2[] = {1, 2, 3, 4, 5};
    int arr3[] = {5, 4, 3, 2, 1};
    int arr4[] = {3, 3, 3, 3, 3};

    cout << "Quick Sort - Mixed Array\n";
    runTest(arr1, 5);

    cout << "\nQuick Sort - Sorted Array\n";
    runTest(arr2, 5);

    cout << "\nQuick Sort - Reverse Sorted Array\n";
    runTest(arr3, 5);

    cout << "\nQuick Sort - Equal Elements\n";
    runTest(arr4, 5);

    return 0;
}
