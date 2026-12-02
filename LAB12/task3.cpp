#include <iostream>
using namespace std;

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void insertionSort(int arr[], int n) {
    int comparisons = 0;
    int shifts = 0;

    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        cout << "Key: " << key << endl;

        while (j >= 0) {
            comparisons++;

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                j--;
            } else {
                break;
            }
        }

        arr[j + 1] = key;

        cout << "Iteration " << i << ": ";
        printArray(arr, n);
    }

    cout << "Comparisons: " << comparisons << endl;
    cout << "Right shifts: " << shifts << endl;
}

int main() {
    int arr1[] = {6, 2, 4, 5, 1};
    int arr2[] = {1, 2, 4, 5, 6};
    int arr3[] = {6, 5, 4, 2, 1};
    int arr4[] = {1, 2, 4, 3, 5};

    cout << "Insertion Sort - Mixed Array\n";
    insertionSort(arr1, 5);

    cout << "\nInsertion Sort - Sorted Array\n";
    insertionSort(arr2, 5);

    cout << "\nInsertion Sort - Reverse Sorted Array\n";
    insertionSort(arr3, 5);

    cout << "\nInsertion Sort - Nearly Sorted Array\n";
    insertionSort(arr4, 5);

    return 0;
}
