#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
using namespace std;

struct Student {
    int id;
    int marks;
};

// print the records in a row of "id:marks"
void printStudents(Student a[], int n) {
    for (int i = 0; i < n; i++)
        cout << a[i].id << ":" << a[i].marks << "  ";
    cout << endl;
}

// stable counting sort on marks (works with negative marks too)
void countingSort(Student a[], int n, bool verbose) {
    if (n <= 1) return;                       // empty or single element, nothing to sort

    // step 1: find min and max
    int minVal = a[0].marks, maxVal = a[0].marks;
    for (int i = 1; i < n; i++) {
        if (a[i].marks < minVal) minVal = a[i].marks;
        if (a[i].marks > maxVal) maxVal = a[i].marks;
    }
    int k = maxVal - minVal + 1;

    if (k > 10 * n && k > 1000)
        cout << "WARNING: range k = " << k << " is much larger than n = " << n
             << ". Counting sort wastes memory here!" << endl;

    // step 2: allocate (count starts at zero because of the ())
    int* count = new int[k]();
    Student* output = new Student[n];

    // step 3: count occurrences 
    for (int i = 0; i < n; i++)
        count[a[i].marks - minVal]++;

    if (verbose) {
        cout << "count[] before prefix sums (index 0 = marks " << minVal << "):" << endl;
        for (int i = 0; i < k; i++) cout << count[i] << " ";
        cout << endl;
    }

    // step 4: prefix sums
    for (int i = 1; i < k; i++)
        count[i] += count[i - 1];

    if (verbose) {
        cout << "count[] after prefix sums:" << endl;
        for (int i = 0; i < k; i++) cout << count[i] << " ";
        cout << endl;
    }

    // step 5: place from right to left so equal keys keep their order
    for (int i = n - 1; i >= 0; i--) {
        output[--count[a[i].marks - minVal]] = a[i];
    }

    // step 6: copy back and free memory
    for (int i = 0; i < n; i++) a[i] = output[i];
    delete[] count;
    delete[] output;
}

// simple insertion sort on marks, used for the benchmark
void insertionSort(Student a[], int n) {
    for (int i = 1; i < n; i++) {
        Student key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].marks > key.marks) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

bool isSorted(Student a[], int n) {
    for (int i = 1; i < n; i++)
        if (a[i - 1].marks > a[i].marks) return false;
    return true;
}

int main() {
    srand((unsigned)time(0));

    cout << "===== TEST 1: 20 records =====" << endl;
    Student s[20] = {
        {101, 45}, {102, -20}, {103, 90}, {104, 45}, {105, 150},
        {106, -50}, {107, 45}, {108, 0},  {109, 45}, {110, 90},
        {111, -20}, {112, 45}, {113, 120}, {114, 0}, {115, 70},
        {116, -50}, {117, 150}, {118, 33}, {119, 70}, {120, 10}
    };
    int n = 20;
    cout << "Input (id:marks):" << endl;
    printStudents(s, n);

    countingSort(s, n, true);  

    cout << "Sorted output (id:marks):" << endl;
    printStudents(s, n);
    cout << (isSorted(s, n) ? "PASS: sorted" : "FAIL: not sorted") << endl;

    
    cout << "\n===== STABILITY TEST (marks = 45) =====" << endl;
    cout << "Original order of ids: 101 104 107 109 112" << endl;
    cout << "Order after sorting:   ";
    int expected[5] = {101, 104, 107, 109, 112};
    int idx = 0;
    bool stable = true;
    for (int i = 0; i < n; i++) {
        if (s[i].marks == 45) {
            cout << s[i].id << " ";
            if (idx < 5 && s[i].id != expected[idx]) stable = false;
            idx++;
        }
    }
    cout << endl << (stable && idx == 5 ? "PASS: stable" : "FAIL: not stable") << endl;

    cout << "\n===== EDGE CASES =====" << endl;

    // empty array
    Student* e = new Student[1];
    countingSort(e, 0, false);
    cout << "Empty array: handled without crash" << endl;
    delete[] e;

    // single element
    Student one[1] = {{1, -5}};
    countingSort(one, 1, false);
    cout << "Single element: " << one[0].id << ":" << one[0].marks << endl;

    // all equal
    Student eq[6] = {{1, 7}, {2, 7}, {3, 7}, {4, 7}, {5, 7}, {6, 7}};
    countingSort(eq, 6, false);
    cout << "All equal (ids should stay 1..6): ";
    printStudents(eq, 6);

    // very large range
    Student big[5] = {{1, 1000000}, {2, -1000000}, {3, 0}, {4, 500}, {5, -999}};
    cout << "Large range test:" << endl;
    countingSort(big, 5, false);
    printStudents(big, 5);
   
    cout << "\n===== BENCHMARK =====" << endl;
    cout << left << setw(10) << "n" << setw(22) << "Counting sort (s)"
         << setw(22) << "Insertion sort (s)" << endl;

    int sizes[3] = {1000, 10000, 100000};
    for (int t = 0; t < 3; t++) {
        int N = sizes[t];
        Student* a1 = new Student[N];
        Student* a2 = new Student[N];
        for (int i = 0; i < N; i++) {
            a1[i].id = i;
            a1[i].marks = rand() % 201 - 50;      // -50 to 150
            a2[i] = a1[i];                        // same data for both sorts
        }

        clock_t st = clock();
        countingSort(a1, N, false);
        double tCount = double(clock() - st) / CLOCKS_PER_SEC;

        st = clock();
        insertionSort(a2, N);
        double tIns = double(clock() - st) / CLOCKS_PER_SEC;

        cout << left << setw(10) << N << setw(22) << fixed << setprecision(6) << tCount
             << setw(22) << tIns
             << (isSorted(a1, N) && isSorted(a2, N) ? "PASS" : "FAIL") << endl;
        delete[] a1;
        delete[] a2;
    }
    return 0;
}