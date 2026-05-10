  /*
    Windows does not support user defined reductions.
    This program may not run on MVSC++ compilers for Windows.
    Please use Linux Environment.[You can try using "windows subsystem for linux"]
  */

  #include<iostream>
  #include<omp.h>

  using namespace std;
  int minval(int arr[], int n){
    int minval = arr[0];
    #pragma omp parallel for reduction(min : minval)
      for(int i = 0; i < n; i++){
        if(arr[i] < minval) minval = arr[i];
      }
    return minval;
  }

  int maxval(int arr[], int n){
    int maxval = arr[0];
    #pragma omp parallel for reduction(max : maxval)
      for(int i = 0; i < n; i++){
        if(arr[i] > maxval) maxval = arr[i];
      }
    return maxval;
  }

  int sum(int arr[], int n){
    int sum = 0;
    #pragma omp parallel for reduction(+ : sum)
      for(int i = 0; i < n; i++){
        sum += arr[i];
      }
    return sum;
  }

  double average(int arr[], int n){
    return (double)sum(arr, n) / n;
  }

  int main(){
    int n = 5;
    int arr[] = {1,2,3,4,5};
    cout << "The minimum value is: " << minval(arr, n) << '\n';
    cout << "The maximum value is: " << maxval(arr, n) << '\n';
    cout << "The summation is: " << sum(arr, n) << '\n';
    cout << "The average is: " << average(arr, n) << '\n';
    return 0;
  }


  # OpenMP Program Explanation

This program uses **OpenMP** for parallel processing to calculate:

* Minimum value
* Maximum value
* Sum
* Average

from an array.

OpenMP allows multiple CPU threads to execute loops simultaneously.

---

# Header Files

```cpp
#include<iostream>
#include<omp.h>
```

* `iostream` → for input/output
* `omp.h` → OpenMP library

---

# Namespace

```cpp
using namespace std;
```

Allows use of `cout` without `std::`.

---

# Minimum Function

```cpp
int minval(int arr[], int n)
```

Finds minimum element.

---

## Initial Minimum

```cpp
int minval = arr[0];
```

Assume first element is minimum.

---

# OpenMP Parallel Loop

```cpp
#pragma omp parallel for reduction(min : minval)
```

This tells OpenMP:

* Split loop among multiple threads
* Use reduction operation for minimum

---

# Reduction Formula

OpenMP combines thread results safely.

Concept:

minval = \min(minval, arr[i])

---

# Loop

```cpp
for(int i = 0; i < n; i++)
```

Each thread checks different array elements.

---

# Comparison

```cpp
if(arr[i] < minval)
    minval = arr[i];
```

Updates minimum value.

---

# Maximum Function

```cpp
#pragma omp parallel for reduction(max : maxval)
```

Uses maximum reduction.

Formula:

maxval = \max(maxval, arr[i])

---

# Sum Function

```cpp
#pragma omp parallel for reduction(+ : sum)
```

Parallel addition.

Formula:

sum = \sum_{i=0}^{n-1} arr[i]

---

# Average Function

```cpp
return (double)sum(arr, n) / n;
```

Average Formula:

Average = \frac{\sum arr[i]}{n}

---

# Main Function

```cpp
int n = 5;
int arr[] = {1,2,3,4,5};
```

Array contains:

```text
1 2 3 4 5
```

---

# Output Statements

```cpp
cout << "The minimum value is: "
```

Prints results.

---

# Expected Output

```text
The minimum value is: 1
The maximum value is: 5
The summation is: 15
The average is: 3
```

---

# Manual Calculation

Array:

```text
1 2 3 4 5
```

---

## Minimum

[
1
]

---

## Maximum

[
5
]

---

## Sum

[
1+2+3+4+5 = 15
]

---

## Average

[
\frac{15}{5} = 3
]

---

# Input to Give

No input required.

Array is already initialized.

---

# How OpenMP Works Here

Without OpenMP:

* One CPU executes loop sequentially

With OpenMP:

* Multiple CPU threads divide loop work

Example:

* Thread 1 → checks first part
* Thread 2 → checks second part

Then reduction combines results.

---

# What is Reduction?

Reduction combines results from multiple threads safely.

Examples:

| Reduction | Purpose |
| --------- | ------- |
| `+`       | Sum     |
| `min`     | Minimum |
| `max`     | Maximum |

---

# Compilation Commands

---

## Linux (GCC)

Save file as:

```text
omp.cpp
```

Compile:

```bash
g++ -fopenmp omp.cpp -o omp
```

Run:

```bash
./omp
```

---

## Windows (MinGW)

```bash
g++ -fopenmp omp.cpp -o omp.exe
```

---

# Why MSVC May Fail

MSVC compiler has limited support for:

* `min`
* `max`
  reduction operations in OpenMP.

Better to use:

* GCC
* WSL
* Linux

---

# Important OpenMP Concepts

| Concept      | Meaning                   |
| ------------ | ------------------------- |
| OpenMP       | Parallel programming API  |
| Thread       | Execution unit            |
| Parallel for | Splits loop among threads |
| Reduction    | Combines thread results   |

---

# Viva Questions and Answers

---

## 1. What is OpenMP?

OpenMP is an API for parallel programming on CPUs.

---

## 2. What does `#pragma omp parallel for` do?

It parallelizes loop execution using multiple threads.

---

## 3. What is reduction in OpenMP?

Reduction combines results from multiple threads into one variable safely.

---

## 4. Why use reduction?

To avoid race conditions.

---

## 5. What is a race condition?

When multiple threads modify the same variable simultaneously causing incorrect results.

---

## 6. What is the difference between sequential and parallel execution?

| Sequential | Parallel         |
| ---------- | ---------------- |
| One thread | Multiple threads |
| Slower     | Faster           |

---

## 7. What is the use of `omp.h`?

Contains OpenMP functions and directives.

---

## 8. Which compiler flag enables OpenMP?

```bash
-fopenmp
```

---

## 9. What is the complexity?

Each operation:

* Minimum → (O(n))
* Maximum → (O(n))
* Sum → (O(n))

Parallel execution reduces practical runtime.

---

## 10. What are advantages of OpenMP?

* Easy parallelization
* Faster execution
* Uses multiple CPU cores

---

## 11. Difference between OpenMP and CUDA?

| OpenMP          | CUDA            |
| --------------- | --------------- |
| CPU parallelism | GPU parallelism |
| Uses CPU cores  | Uses GPU cores  |
| Easier          | More powerful   |

---

## 12. Why use multiple threads?

To improve performance.

---

# Short Viva Summary

* OpenMP is used for CPU parallel programming
* `parallel for` splits loops among threads
* `reduction` safely combines results
* Program calculates min, max, sum, average
* Faster than sequential execution
* `-fopenmp` flag enables OpenMP support
