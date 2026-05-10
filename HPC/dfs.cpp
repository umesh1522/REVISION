#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

class Graph {

    int V;
    vector<vector<int>> adj;

public:

    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // DFS Utility Function
    void parallelDFSUtil(int node,
                         vector<bool> &visited) {

        bool alreadyVisited;

        #pragma omp critical
        {
            alreadyVisited = visited[node];

            if (!visited[node]) {

                visited[node] = true;

                cout << node << " ";
            }
        }

        if (alreadyVisited)
            return;

        #pragma omp parallel for
        for (int i = 0; i < adj[node].size(); i++) {

            int neighbor = adj[node][i];

            if (!visited[neighbor]) {

                #pragma omp task
                parallelDFSUtil(neighbor,
                                visited);
            }
        }
    }

    // Parallel DFS
    void parallelDFS(int start) {

        vector<bool> visited(V, false);

        cout << "\nParallel DFS Traversal: ";

        #pragma omp parallel
        {
            #pragma omp single
            {
                parallelDFSUtil(start,
                                visited);
            }
        }

        cout << endl;
    }
};

int main() {

    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < E; i++) {

        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;

    g.parallelDFS(start);

    return 0;
}

//C:\Users\DELL\Downloads\winlibs-x86_64-posix-seh-gcc-16.1.0-mingw-w64ucrt-14.0.0-r1\mingw64\bin\g++.exe bfs.cpp -fopenmp -o bfs
Here are **important viva theory questions** for your **Parallel DFS (OpenMP Graph program)** practical, along with **simple answers** you can speak directly.

---

# 🔷 🔥 Viva Questions & Answers

## 1. What is a graph?

A graph is a collection of **vertices (nodes)** and **edges (connections between nodes)**.

Example: Cities connected by roads.

---

## 2. What is DFS?

DFS (Depth First Search) is a graph traversal technique where we:

* Start from a node
* Go as deep as possible before backtracking

---

## 3. What is Parallel DFS?

Parallel DFS is DFS where:

* Multiple nodes are explored **at the same time**
* Uses multithreading (OpenMP)
* Improves performance on large graphs

---

## 4. What is OpenMP?

OpenMP is a library used for:

* Parallel programming in C/C++
* Uses compiler directives like `#pragma omp`

---

## 5. Why do we use adjacency list?

Because:

* It saves memory
* Efficient for sparse graphs
* Fast to traverse neighbors

---

## 6. What is `vector<vector<int>> adj`?

It is an adjacency list:

* Each index represents a node
* Stores list of connected nodes

---

## 7. Why do we use `visited[]` array?

To:

* Avoid revisiting same node
* Prevent infinite loops in cycles

---

## 8. What is `#pragma omp parallel`?

It creates **multiple threads** to execute code simultaneously.

---

## 9. What is `#pragma omp single`?

Only one thread executes the DFS starting function, others wait.

---

## 10. What is `#pragma omp task`?

It creates a **new independent task (thread-like execution)** for recursion.

---

## 11. Why do we use `critical` section?

Because:

* Multiple threads may access `visited[]` at same time
* Critical section ensures **only one thread modifies it at a time**
* Prevents race condition

---

## 12. What is race condition?

A race condition happens when:

* Multiple threads access and modify shared data simultaneously
* Result becomes incorrect or unpredictable

---

## 13. Difference between normal DFS and Parallel DFS?

| Normal DFS              | Parallel DFS     |
| ----------------------- | ---------------- |
| Single thread           | Multiple threads |
| Sequential              | Concurrent       |
| Slower for large graphs | Faster execution |

---

## 14. What is adjacency list advantage?

* Efficient memory usage
* Good for large sparse graphs
* Faster traversal of neighbors

---

## 15. Why is OpenMP used in DFS?

Because:

* DFS can explore multiple branches
* Parallel execution reduces time complexity in large graphs

---

## 16. Is DFS always faster in parallel?

No ❌
Because:

* Overhead of threads
* Small graphs may run slower in parallel

---

## 17. What is graph traversal?

Process of visiting all nodes of a graph systematically.

---

## 18. What is difference between BFS and DFS?

| BFS                              | DFS                              |
| -------------------------------- | -------------------------------- |
| Level-wise traversal             | Depth-wise traversal             |
| Uses queue                       | Uses stack/recursion             |
| Finds shortest path (unweighted) | Does not guarantee shortest path |

---

## 19. What is recursion in DFS?

DFS calls itself for each neighbor node until all nodes are visited.

---

## 20. What is purpose of `adj[node][i]`?

It accesses the **i-th neighbor of a node** in adjacency list.

---

# 🔥 Very Important Viva One-liners

✔ Graph = nodes + edges
✔ DFS = deep traversal
✔ OpenMP = parallel processing tool
✔ visited[] = avoids repetition
✔ task = parallel recursion unit
✔ critical = avoids race condition

---

# 🎯 If you want more help:

I can also give you:
✔ Most frequently asked viva questions (top 10)
✔ Short answers for last-minute revision
✔ Possible tricky viva questions your teacher may ask
✔ Dry run of your code step-by-step

Just tell 👍
