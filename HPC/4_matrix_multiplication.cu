#include <stdio.h>

#define N 4   // Matrix size (you can increase)

__global__ void matrixMul(int A[N][N], int B[N][N], int C[N][N]) {
    int row = threadIdx.y;
    int col = threadIdx.x;

    int sum = 0;

    for (int k = 0; k < N; k++) {
        sum += A[row][k] * B[k][col];
    }

    C[row][col] = sum;
}

int main() {
    int A[N][N], B[N][N], C[N][N];

    // Initialize matrices
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = i + j;
            B[i][j] = i * j;
        }
    }

    int (*d_A)[N], (*d_B)[N], (*d_C)[N];

    cudaMalloc((void**)&d_A, sizeof(int) * N * N);
    cudaMalloc((void**)&d_B, sizeof(int) * N * N);
    cudaMalloc((void**)&d_C, sizeof(int) * N * N);

    cudaMemcpy(d_A, A, sizeof(int) * N * N, cudaMemcpyHostToDevice);
    cudaMemcpy(d_B, B, sizeof(int) * N * N, cudaMemcpyHostToDevice);

    dim3 threadsPerBlock(N, N);

    matrixMul<<<1, threadsPerBlock>>>(d_A, d_B, d_C);

    cudaMemcpy(C, d_C, sizeof(int) * N * N, cudaMemcpyDeviceToHost);

    printf("Result Matrix:\n");
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", C[i][j]);
        }
        printf("\n");
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}

# CUDA Matrix Multiplication Program Explanation

This CUDA program performs **Matrix Multiplication on GPU**.

It multiplies two matrices:

[
C = A \times B
]

where:

* `A` = first matrix
* `B` = second matrix
* `C` = result matrix

---

# Matrix Multiplication Formula

For every element:

C[i][j] = \sum_{k=0}^{N-1} A[i][k] \times B[k][j]

---

# Code Explanation

---

## Header File

```cpp
#include <stdio.h>
```

Used for printing output.

---

# Matrix Size

```cpp
#define N 4
```

Matrix size = `4 × 4`

You can increase it.

---

# CUDA Kernel Function

```cpp
__global__ void matrixMul(int A[N][N], int B[N][N], int C[N][N])
```

* `__global__` → function runs on GPU
* Called from CPU
* Executes in parallel

---

# Thread Index

```cpp
int row = threadIdx.y;
int col = threadIdx.x;
```

Each GPU thread computes one matrix element.

Example:

* Thread `(0,0)` → calculates `C[0][0]`
* Thread `(1,2)` → calculates `C[1][2]`

---

# Sum Variable

```cpp
int sum = 0;
```

Stores multiplication result.

---

# Matrix Multiplication Loop

```cpp
for (int k = 0; k < N; k++) {
    sum += A[row][k] * B[k][col];
}
```

Implements:

[
C[row][col] = \sum A[row][k] \times B[k][col]
]

---

# Store Result

```cpp
C[row][col] = sum;
```

Stores computed value.

---

# Main Function

---

# Host Matrices (CPU Memory)

```cpp
int A[N][N], B[N][N], C[N][N];
```

* `A` → Input matrix 1
* `B` → Input matrix 2
* `C` → Output matrix

---

# Matrix Initialization

```cpp
A[i][j] = i + j;
B[i][j] = i * j;
```

Generated matrices:

---

## Matrix A

|   | 0 | 1 | 2 | 3 |
| - | - | - | - | - |
| 0 | 0 | 1 | 2 | 3 |
| 1 | 1 | 2 | 3 | 4 |
| 2 | 2 | 3 | 4 | 5 |
| 3 | 3 | 4 | 5 | 6 |

---

## Matrix B

|   | 0 | 1 | 2 | 3 |
| - | - | - | - | - |
| 0 | 0 | 0 | 0 | 0 |
| 1 | 0 | 1 | 2 | 3 |
| 2 | 0 | 2 | 4 | 6 |
| 3 | 0 | 3 | 6 | 9 |

---

# Device Memory (GPU)

```cpp
int (*d_A)[N], (*d_B)[N], (*d_C)[N];
```

Pointers to GPU matrices.

---

# Allocate GPU Memory

```cpp
cudaMalloc((void**)&d_A, sizeof(int) * N * N);
```

Allocates memory on GPU.

Same for:

* `d_B`
* `d_C`

---

# Copy CPU → GPU

```cpp
cudaMemcpy(d_A, A, sizeof(int) * N * N, cudaMemcpyHostToDevice);
```

Transfers matrices to GPU.

---

# Define Threads

```cpp
dim3 threadsPerBlock(N, N);
```

Creates:

[
4 \times 4 = 16
]

threads.

Each thread computes one output element.

---

# Kernel Launch

```cpp
matrixMul<<<1, threadsPerBlock>>>(d_A, d_B, d_C);
```

Launches:

* 1 block
* 4×4 threads

---

# Copy Result GPU → CPU

```cpp
cudaMemcpy(C, d_C, sizeof(int) * N * N, cudaMemcpyDeviceToHost);
```

Copies output matrix back.

---

# Print Result

```cpp
printf("%d ", C[i][j]);
```

Prints result matrix.

---

# Expected Output

```text
Result Matrix:
0 14 28 42
0 20 40 60
0 26 52 78
0 32 64 96
```

---

# Manual Calculation Example

Find:

[
C[0][1]
]

Using:

Row 0 of A:
[
[0,1,2,3]
]

Column 1 of B:
[
[0,1,2,3]
]

Multiply:

[
(0×0)+(1×1)+(2×2)+(3×3)
]

[
0+1+4+9 = 14
]

So:

[
C[0][1]=14
]

---

# Input to Give

No manual input needed.

Matrices are automatically initialized.

---

# Parallelism in This Program

Each GPU thread computes one matrix element:

| Thread | Computes |
| ------ | -------- |
| (0,0)  | C[0][0]  |
| (0,1)  | C[0][1]  |
| (1,0)  | C[1][0]  |

All execute simultaneously.

---

# Compilation Command

Save file as:

```text
matrixMul.cu
```

Compile:

```bash
nvcc matrixMul.cu -o matrixMul
```

Run:

```bash
matrixMul
```

Windows:

```bash
matrixMul.exe
```

---

# Important CUDA Concepts Used

| Concept    | Meaning               |
| ---------- | --------------------- |
| Kernel     | GPU function          |
| Thread     | Small execution unit  |
| Block      | Group of threads      |
| Host       | CPU                   |
| Device     | GPU                   |
| cudaMalloc | GPU memory allocation |
| cudaMemcpy | Data transfer         |

---

# Viva Questions and Answers

---

## 1. What is matrix multiplication?

Operation where rows of first matrix multiply columns of second matrix.

---

## 2. What does CUDA do here?

Performs matrix multiplication in parallel on GPU.

---

## 3. Why use `threadIdx.x` and `threadIdx.y`?

To identify:

* row
* column

for each thread.

---

## 4. What is `dim3`?

CUDA datatype for defining:

* 1D
* 2D
* 3D thread/block dimensions.

---

## 5. How many threads are created?

[
4 \times 4 = 16
]

threads.

---

## 6. What does each thread calculate?

One element of result matrix.

---

## 7. Why use GPU for matrix multiplication?

Matrix operations are highly parallel and GPU is faster.

---

## 8. What is `cudaMemcpy`?

Transfers data between CPU and GPU.

---

## 9. Why allocate memory on GPU?

GPU kernel cannot directly access CPU memory.

---

## 10. Difference between CPU and GPU execution?

| CPU                          | GPU                |
| ---------------------------- | ------------------ |
| Sequential                   | Parallel           |
| Few cores                    | Thousands of cores |
| Slower for matrix operations | Faster             |

---

## 11. What is the time complexity?

Matrix multiplication complexity:

O(N^3)

Because:

* 3 nested loops logically exist.

---

## 12. Why only one block is used?

Because matrix size is small (`4×4`).

Large matrices use multiple blocks.

---

# Short Viva Summary

* CUDA performs parallel matrix multiplication
* Each thread computes one element
* `threadIdx.x` → column
* `threadIdx.y` → row
* GPU memory allocated using `cudaMalloc`
* Data transferred using `cudaMemcpy`
* Kernel executes on GPU
* Faster than CPU for large matrices
`   