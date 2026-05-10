#include <stdio.h>

__global__ void vectorAdd(int *A, int *B, int *C, int n) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) {
        C[i] = A[i] + B[i];
    }
}

int main() {
    int n = 1024;

    int h_A[n], h_B[n], h_C[n];

    // Initialize vectors
    for (int i = 0; i < n; i++) {
        h_A[i] = i;
        h_B[i] = i * 2;
    }

    int *d_A, *d_B, *d_C;

    cudaMalloc((void**)&d_A, n * sizeof(int));
    cudaMalloc((void**)&d_B, n * sizeof(int));
    cudaMalloc((void**)&d_C, n * sizeof(int));

    cudaMemcpy(d_A, h_A, n * sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, h_B, n * sizeof(int), cudaMemcpyHostToDevice);

    int blockSize = 256;
    int gridSize = (n + blockSize - 1) / blockSize;

    vectorAdd<<<gridSize, blockSize>>>(d_A, d_B, d_C, n);

    cudaMemcpy(h_C, d_C, n * sizeof(int), cudaMemcpyDeviceToHost);

    printf("First 10 Results:\n");
    for (int i = 0; i < 10; i++) {
        printf("%d + %d = %d\n", h_A[i], h_B[i], h_C[i]);
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}

//

# CUDA Vector Addition Program Explanation

This program performs **Vector Addition using CUDA GPU programming**.

It adds two arrays:

[
C[i] = A[i] + B[i]
]

using parallel threads on the GPU.

---

# Step-by-Step Code Explanation

```cpp
#include <stdio.h>
```

Used for `printf()`.

---

# CUDA Kernel Function

```cpp
__global__ void vectorAdd(int *A, int *B, int *C, int n)
```

* `__global__` means this function runs on the **GPU**
* Called from CPU but executed on GPU

Parameters:

* `A` → First vector
* `B` → Second vector
* `C` → Result vector
* `n` → Size of vectors

---

## Thread Index Calculation

```cpp
int i = blockIdx.x * blockDim.x + threadIdx.x;
```

This calculates the unique index for each thread.

Formula:

i = blockIdx.x \times blockDim.x + threadIdx.x

Where:

* `blockIdx.x` → Block number
* `blockDim.x` → Threads per block
* `threadIdx.x` → Thread number inside block

---

## Boundary Check

```cpp
if (i < n)
```

Ensures thread does not access memory outside array.

---

## Vector Addition

```cpp
C[i] = A[i] + B[i];
```

Each GPU thread adds one element.

---

# Main Function

```cpp
int n = 1024;
```

Vector size = 1024 elements.

---

# Host Arrays (CPU Memory)

```cpp
int h_A[n], h_B[n], h_C[n];
```

* `h_A` → Input vector A
* `h_B` → Input vector B
* `h_C` → Output vector

`h` means Host (CPU).

---

# Initialize Arrays

```cpp
for (int i = 0; i < n; i++) {
    h_A[i] = i;
    h_B[i] = i * 2;
}
```

Values become:

| i | A[i] | B[i] |
| - | ---- | ---- |
| 0 | 0    | 0    |
| 1 | 1    | 2    |
| 2 | 2    | 4    |
| 3 | 3    | 6    |

---

# Device Memory (GPU Memory)

```cpp
int *d_A, *d_B, *d_C;
```

`d` means Device (GPU).

---

# Allocate GPU Memory

```cpp
cudaMalloc((void**)&d_A, n * sizeof(int));
```

Allocates memory on GPU.

Same for:

* `d_B`
* `d_C`

---

# Copy Data CPU → GPU

```cpp
cudaMemcpy(d_A, h_A, n * sizeof(int), cudaMemcpyHostToDevice);
```

Copies arrays from CPU to GPU.

---

# Block Size

```cpp
int blockSize = 256;
```

256 threads per block.

---

# Grid Size Calculation

```cpp
int gridSize = (n + blockSize - 1) / blockSize;
```

Formula:

gridSize = \frac{n + blockSize - 1}{blockSize}

For:

* `n = 1024`
* `blockSize = 256`

[
gridSize = \frac{1024 + 255}{256} = 4
]

So:

* 4 blocks
* Each block = 256 threads
* Total threads = 1024

---

# Kernel Launch

```cpp
vectorAdd<<<gridSize, blockSize>>>(d_A, d_B, d_C, n);
```

CUDA launch syntax:

```cpp
<<<number_of_blocks, threads_per_block>>>
```

Here:

```cpp
<<<4,256>>>
```

---

# Copy Result GPU → CPU

```cpp
cudaMemcpy(h_C, d_C, n * sizeof(int), cudaMemcpyDeviceToHost);
```

Copies output back to CPU.

---

# Printing Output

```cpp
for (int i = 0; i < 10; i++)
```

Prints first 10 results only.

---

# Expected Output

```text
First 10 Results:
0 + 0 = 0
1 + 2 = 3
2 + 4 = 6
3 + 6 = 9
4 + 8 = 12
5 + 10 = 15
6 + 12 = 18
7 + 14 = 21
8 + 16 = 24
9 + 18 = 27
```

---

# Input to Give

No manual input needed.

Program automatically generates arrays.

---

# How Parallelism Works

Instead of one CPU processing all elements:

* Thread 0 → adds element 0
* Thread 1 → adds element 1
* Thread 2 → adds element 2

All execute simultaneously on GPU.

---

# Compilation Command

Save file as:

```text
vectorAdd.cu
```

Compile:

```bash
nvcc vectorAdd.cu -o vectorAdd
```

Run:

```bash
vectorAdd
```

Windows:

```bash
vectorAdd.exe
```

---

# Important CUDA Terms

| Term   | Meaning              |
| ------ | -------------------- |
| Host   | CPU                  |
| Device | GPU                  |
| Kernel | GPU function         |
| Thread | Small execution unit |
| Block  | Group of threads     |
| Grid   | Collection of blocks |

---

# Viva Questions and Answers

## 1. What is CUDA?

CUDA is a parallel computing platform by [NVIDIA](https://developer.nvidia.com/cuda-zone?utm_source=chatgpt.com) used for GPU programming.

---

## 2. What is a kernel function?

A function executed on GPU.

Example:

```cpp
__global__ void vectorAdd()
```

---

## 3. Difference between CPU and GPU?

| CPU                   | GPU                           |
| --------------------- | ----------------------------- |
| Few cores             | Thousands of cores            |
| Sequential processing | Parallel processing           |
| Good for logic        | Good for massive calculations |

---

## 4. What does `__global__` mean?

Function runs on GPU and called from CPU.

---

## 5. Why use `cudaMalloc()`?

To allocate memory on GPU.

---

## 6. Why use `cudaMemcpy()`?

To transfer data between CPU and GPU.

---

## 7. What is block size?

Number of threads in one block.

---

## 8. Why calculate grid size?

To ensure enough threads for all elements.

---

## 9. Why use `if(i<n)`?

Avoids invalid memory access.

---

## 10. What is thread indexing formula?

i = blockIdx.x \times blockDim.x + threadIdx.x

---

## 11. What happens if GPU is absent?

Program won't run properly because CUDA requires NVIDIA GPU.

---

## 12. What is the advantage of CUDA?

Very fast execution for large parallel tasks.

---

# Time Complexity

Sequential CPU:

[
O(n)
]

CUDA:

* Still (O(n)) work
* But executed in parallel, so much faster practically.

---

# Short Viva Summary

* CUDA = GPU programming
* Kernel = GPU function
* Host = CPU
* Device = GPU
* `cudaMalloc` = GPU memory allocation
* `cudaMemcpy` = data transfer
* Threads run in parallel
* Vector addition done simultaneously on GPU
