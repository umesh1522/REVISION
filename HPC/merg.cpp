#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <omp.h>

using namespace std;

#define SIZE 10000

// ============================
// Merge Function
// ============================
void merge(vector<int>& arr, int l, int m, int r) {

    vector<int> left(arr.begin() + l, arr.begin() + m + 1);
    vector<int> right(arr.begin() + m + 1, arr.begin() + r + 1);

    int i = 0, j = 0, k = l;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j])
            arr[k++] = left[i++];
        else
            arr[k++] = right[j++];
    }

    while (i < left.size())
        arr[k++] = left[i++];

    while (j < right.size())
        arr[k++] = right[j++];
}

// ============================
// Sequential Merge Sort
// ============================
void mergeSortSeq(vector<int>& arr, int l, int r) {

    if (l < r) {
        int m = (l + r) / 2;

        mergeSortSeq(arr, l, m);
        mergeSortSeq(arr, m + 1, r);

        merge(arr, l, m, r);
    }
}

// ============================
// Parallel Merge Sort
// ============================
void mergeSortParallel(vector<int>& arr, int l, int r, int depth) {

    if (l < r) {
        int m = (l + r) / 2;

        if (depth <= 0) {
            mergeSortSeq(arr, l, m);
            mergeSortSeq(arr, m + 1, r);
        }
        else {
            #pragma omp parallel sections
            {
                #pragma omp section
                mergeSortParallel(arr, l, m, depth - 1);

                #pragma omp section
                mergeSortParallel(arr, m + 1, r, depth - 1);
            }
        }

        merge(arr, l, m, r);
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

    // Sequential Merge Sort
    temp = arr;
    start = omp_get_wtime();
    mergeSortSeq(temp, 0, SIZE - 1);
    end = omp_get_wtime();

    cout << "Sequential Merge Sort Time: " << end - start << " sec\n";

    // Parallel Merge Sort
    temp = arr;
    start = omp_get_wtime();
    mergeSortParallel(temp, 0, SIZE - 1, 4);
    end = omp_get_wtime();

    cout << "Parallel Merge Sort Time: " << end - start << " sec\n";

    return 0;
}

// Here are **important viva questions for Merge Sort (Sequential + Parallel OpenMP)** based on your practical.

// ---

// # 🔷 🔥 Basic Questions

// ## 1. What is Merge Sort?

// Merge Sort is a **divide and conquer sorting algorithm** that divides the array into halves, sorts them, and then merges them.

// ---

// ## 2. What is the idea of Merge Sort?

// 👉 Divide array → sort subarrays → merge sorted arrays

// ---

// ## 3. What is time complexity of Merge Sort?

// 👉 **O(n log n)** in all cases (best, average, worst)

// ---

// ## 4. What is space complexity of Merge Sort?

// 👉 O(n) (extra space needed for merging)

// ---

// # 🔷 🔥 Code-Based Questions

// ## 5. What does the `merge()` function do?

// It combines two sorted subarrays into one sorted array.

// ---

// ## 6. Why do we create `left[]` and `right[]` arrays?

// To store divided parts of the main array for merging.

// ---

// ## 7. What is `mid (m)` in merge sort?

// It is the middle index used to divide the array:

// ```cpp
// m = (l + r) / 2;
// ```

// ---

// # 🔷 🔥 Sequential Merge Sort Questions

// ## 8. What is recursive function in merge sort?

// Function that calls itself to divide array until single elements remain.

// ---

// ## 9. Why is recursion used?

// Because Merge Sort works on **divide and conquer strategy**.

// ---

// # 🔷 🔥 Parallel Merge Sort Questions

// ## 10. What is Parallel Merge Sort?

// It is merge sort where left and right halves are sorted simultaneously using OpenMP.

// ---

// ## 11. Which OpenMP directive is used in your code?

// 👉 `#pragma omp parallel sections`

// ---

// ## 12. What is `sections` in OpenMP?

// It divides code into independent blocks that run in parallel.

// ---

// ## 13. Why do we use `depth` in parallel merge sort?

// To control:

// * Number of parallel threads
// * Avoid creating too many threads

// ---

// ## 14. Why do we switch to sequential sort when depth <= 0?

// To reduce overhead of creating threads for small subarrays.

// ---

// # 🔷 🔥 Conceptual Questions

// ## 15. Why is Merge Sort better than Bubble Sort?

// ✔ Faster (O(n log n))
// ✔ Efficient for large datasets
// ✔ Stable sorting algorithm

// ---

// ## 16. Is Merge Sort in-place?

// 👉 No ❌ It uses extra memory

// ---

// ## 17. What is merging step?

// Combining two sorted arrays into a single sorted array.

// ---

// ## 18. Where is Merge Sort used in real life?

// * External sorting (large datasets)
// * Databases
// * File sorting systems

// ---

// ## 19. What is divide and conquer?

// A technique where:

// * Problem is divided into smaller parts
// * Each part is solved independently
// * Results are combined

// ---

// ## 20. What is advantage of parallel Merge Sort?

// 👉 Faster execution by sorting subarrays simultaneously.

// ---

// # 🔥 Very Important Viva One-Liners

// ✔ Merge Sort = divide + conquer + merge
// ✔ Time complexity = O(n log n)
// ✔ Uses recursion
// ✔ Parallel uses OpenMP sections
// ✔ More efficient than Bubble Sort

// ---

// # 🎯 If you want next:

// I can give:
// ✅ Short 1–2 line answers for revision
// ✅ Dry run of merge sort (very important for viva)
// ✅ Difference between Bubble vs Merge (interview favorite)
// ✅ Expected viva questions (top 10 only)

// Just tell 👍
