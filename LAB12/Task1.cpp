
#include <iostream>
using namespace std;

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void bubbleSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;

            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
            }
        }

        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

void bubbleSortOptimized(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;

        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;

            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;

                swaps++;
                swapped = true;
            }
        }

        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);

        if (!swapped) {
            cout << "No swaps. Early stopping." << endl;
            break;
        }
    }

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

int main() {
    int arr1[] = {6, 2, 4, 5, 1};
    int arr2[] = {6, 2, 4, 5, 1};
    int arr3[] = {1, 2, 4, 5, 6};
    int arr4[] = {1, 2, 4, 5, 6};

    cout << "Normal Bubble Sort - Mixed Array\n";
    bubbleSort(arr1, 5);

    cout << "\nOptimized Bubble Sort - Mixed Array\n";
    bubbleSortOptimized(arr2, 5);

    cout << "\nNormal Bubble Sort - Sorted Array\n";
    bubbleSort(arr3, 5);

    cout << "\nOptimized Bubble Sort - Sorted Array\n";
    bubbleSortOptimized(arr4, 5);

    return 0;
}
