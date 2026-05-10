#include <iostream>
#include <vector>
#include <queue>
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

    // Parallel BFS
    void parallelBFS(int start) {

        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty()) {

            int size = q.size();

            #pragma omp parallel for
            for (int i = 0; i < size; i++) {

                int node = -1;

                #pragma omp critical
                {
                    if (!q.empty()) {

                        node = q.front();
                        q.pop();

                        cout << node << " ";
                    }
                }

                if (node != -1) {

                    for (int neighbor : adj[node]) {

                        if (!visited[neighbor]) {

                            #pragma omp critical
                            {
                                if (!visited[neighbor]) {

                                    visited[neighbor] = true;
                                    q.push(neighbor);
                                }
                            }
                        }
                    }
                }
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

    g.parallelBFS(start);

    return 0;
}

// Here are **important viva theory questions for BFS (Breadth First Search)** practical, with **simple answers you can speak in viva**.

// ---

// # 🔷 🔥 BFS Viva Questions & Answers

// ## 1. What is BFS?

// BFS (Breadth First Search) is a graph traversal technique where:

// * We visit nodes **level by level**
// * Start from a source node and explore all neighbors first

// ---

// ## 2. What is the main idea of BFS?

// 👉 Visit all nodes at the current depth before moving to the next level.

// ---

// ## 3. Which data structure is used in BFS?

// 👉 **Queue (FIFO – First In First Out)**

// ---

// ## 4. Why do we use a queue in BFS?

// Because:

// * It processes nodes in the order they are discovered
// * Ensures level-wise traversal

// ---

// ## 5. What is adjacency list?

// It is a way to represent graph:

// * Each node stores its neighbors

// Example:

// ```
// 0 → 1, 2  
// 1 → 3  
// 2 → 3  
// ```

// ---

// ## 6. What is visited array?

// It is used to:

// * Avoid revisiting same node
// * Prevent infinite loops in cycles

// ---

// ## 7. What is BFS traversal order?

// 👉 Level by level (like waves)

// Example:

// ```
// Start: 0
// Level 1: 1, 2
// Level 2: 3
// ```

// ---

// ## 8. Difference between BFS and DFS?

// | BFS                                     | DFS                              |
// | --------------------------------------- | -------------------------------- |
// | Uses Queue                              | Uses Stack/Recursion             |
// | Level-wise traversal                    | Depth-wise traversal             |
// | Finds shortest path in unweighted graph | Does not guarantee shortest path |
// | Slower in memory usage                  | Uses less memory                 |

// ---

// ## 9. What is time complexity of BFS?

// 👉 O(V + E)

// * V = vertices
// * E = edges

// ---

// ## 10. What is space complexity of BFS?

// 👉 O(V) (for queue + visited array)

// ---

// ## 11. Where is BFS used?

// * Shortest path in unweighted graph
// * Social networks (friend suggestions)
// * Web crawling
// * GPS navigation

// ---

// ## 12. What is starting point in BFS?

// 👉 A source node (starting vertex given by user)

// ---

// ## 13. What happens if graph is disconnected?

// 👉 BFS will only visit nodes in the connected component of the source node.

// ---

// ## 14. What is level in BFS?

// Nodes that are:

// * Same distance from the source node

// ---

// ## 15. Why BFS is called level order traversal?

// Because:

// * It visits nodes **level by level**

// ---

// ## 16. Can BFS use recursion?

// 👉 No ❌
// BFS is usually implemented using **queue**, not recursion.

// ---

// ## 17. What is queue operation in BFS?

// * Enqueue → add node
// * Dequeue → remove node

// ---

// ## 18. What is the main advantage of BFS?

// 👉 It finds the **shortest path in an unweighted graph**

// ---

// ## 19. What is disadvantage of BFS?

// * Uses more memory compared to DFS
// * Queue can grow large

// ---

// ## 20. What is BFS algorithm steps?

// 1. Start from source node
// 2. Mark visited
// 3. Enqueue node
// 4. While queue not empty:

//    * Dequeue node
//    * Visit neighbors
//    * Enqueue unvisited neighbors

// ---

// # 🔥 Very Important Viva One-Liners

// ✔ BFS = Level-wise traversal
// ✔ Uses Queue
// ✔ Finds shortest path (unweighted)
// ✔ Uses visited array
// ✔ Time complexity = O(V + E)

// ---

// # 🎯 If you want next:

// I can also give:
// ✅ BFS C++ code explanation (line by line)
// ✅ BFS vs DFS tricky viva questions
// ✅ Common interview questions from graphs
// ✅ Dry run example (very important for exams)

// Just tell 👍
