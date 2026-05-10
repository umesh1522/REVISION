#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>

using namespace std;

#define SIZE 10000

// ============================
// Sequential Bubble Sort
// ============================
void bubbleSortSeq(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ============================
// Parallel Bubble Sort
// ============================
void bubbleSortParallel(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n; i++) {

        // EVEN PHASE
        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }

        // ODD PHASE
        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// ============================
// Utility Function
// ============================
void generateRandom(vector<int>& arr) {
    for (int& x : arr) {
        x = rand() % 100000;
    }
}

// ============================
// Main
// ============================
int main() {

    vector<int> arr(SIZE), temp;

    srand(time(0));
    generateRandom(arr);

    double start, end;

    // Sequential Bubble Sort
    temp = arr;
    start = omp_get_wtime();
    bubbleSortSeq(temp);
    end = omp_get_wtime();

    cout << "Sequential Bubble Sort Time: " << end - start << " sec\n";

    // Parallel Bubble Sort
    temp = arr;
    start = omp_get_wtime();
    bubbleSortParallel(temp);
    end = omp_get_wtime();

    cout << "Parallel Bubble Sort Time: " << end - start << " sec\n";

    return 0;
}

// Here are **important viva questions from your Bubble Sort (Sequential + Parallel OpenMP) practical**, exactly what teachers usually ask.

// ---

// # 🔷 🔥 Basic Questions

// ## 1. What is Bubble Sort?

// Bubble Sort is a sorting algorithm where adjacent elements are compared and swapped if they are in wrong order.

// ---

// ## 2. What is the time complexity of Bubble Sort?

// 👉 O(n²) in all cases (best, average, worst)

// ---

// ## 3. What is space complexity of Bubble Sort?

// 👉 O(1) (in-place sorting)

// ---

// ## 4. Why is Bubble Sort slow?

// Because it uses:

// * Nested loops
// * Many repeated comparisons and swaps

// ---

// # 🔷 🔥 Code-Based Questions

// ## 5. What does `swap(arr[j], arr[j+1])` do?

// It exchanges positions of two elements if they are in wrong order.

// ---

// ## 6. Why do we use `temp = arr` in main?

// To preserve original array for fair comparison between sequential and parallel versions.

// ---

// ## 7. What is `SIZE` in your code?

// It defines number of elements in array (10000).

// ---

// ## 8. What is `generateRandom()` function?

// It fills array with random values for testing sorting performance.

// ---

// # 🔷 🔥 Parallel Bubble Sort Questions

// ## 9. What is Parallel Bubble Sort?

// It is bubble sort where multiple comparisons are done simultaneously using OpenMP.

// ---

// ## 10. Why do we use even-odd phases?

// Because:

// * Even pairs and odd pairs do not overlap
// * So they can be executed in parallel safely

// ---

// ## 11. What is even phase?

// Comparing pairs:
// (0,1), (2,3), (4,5)...

// ---

// ## 12. What is odd phase?

// Comparing pairs:
// (1,2), (3,4), (5,6)...

// ---

// ## 13. Why do we use `#pragma omp parallel for`?

// To run loop iterations in parallel using multiple threads.

// ---

// ## 14. What is OpenMP?

// OpenMP is a library used for parallel programming in C/C++.

// ---

// ## 15. Is Bubble Sort efficient in parallel?

// 👉 Not very efficient because:

// * Many iterations
// * High synchronization overhead

// ---

// # 🔷 🔥 Conceptual Questions

// ## 16. What is the advantage of parallel Bubble Sort?

// 👉 It reduces execution time by performing comparisons simultaneously.

// ---

// ## 17. What is disadvantage of Bubble Sort?

// 👉 Very slow for large datasets (O(n²))

// ---

// ## 18. Where is Bubble Sort used?

// Mostly in:

// * Teaching
// * Small datasets
//   (Not used in real systems)

// ---

// ## 19. What is race condition?

// When multiple threads access shared data at the same time and cause incorrect results.

// ---

// ## 20. Why is race condition not major here?

// Because even-odd phases avoid overlapping comparisons.

// ---

// # 🔥 Very Important Viva One-Liners

// ✔ Bubble Sort = adjacent swapping
// ✔ Complexity = O(n²)
// ✔ Parallel uses even-odd transposition
// ✔ OpenMP = parallel execution tool
// ✔ Best for small datasets only

// ---

// # 🎯 If you want next:

// I can give:
// ✅ Most expected viva questions (top 10 only)
// ✅ Short answers to memorize (1–2 lines each)
// ✅ Dry run example (very important)
// ✅ Merge Sort viva questions also

// Just tell 👍
