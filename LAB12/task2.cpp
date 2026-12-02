#include <iostream>
using namespace std;

// External assistance: ChatGPT for implementation guidance.

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void selectionSort(int arr[], int n) {
    int comparisons = 0;
    int swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            comparisons++;

            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        if (minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            swaps++;
        }

        cout << "Pass " << i + 1 << ": ";
        printArray(arr, n);
    }

    cout << "Comparisons: " << comparisons << endl;
    cout << "Swaps: " << swaps << endl;
}

int main() {
    int arr1[] = {6, 2, 4, 5, 1};
    int arr2[] = {1, 2, 4, 5, 6};

    cout << "Selection Sort - Mixed Array\n";
    selectionSort(arr1, 5);

    cout << "\nSelection Sort - Sorted Array\n";
    selectionSort(arr2, 5);

    return 0;
}
