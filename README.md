# CIS-277 Assignment 5: Campus Graph Search with BFS and DFS

## Student
Hana Sapunxhiu

## Design

### Initial Plan
To turn a pair into two neighbor entries, I'll use `buildGraph` to add each edge `{u, v}` to the adjacency list from both directions (`v` should be pushed into `graph[u]` and `u` into `graph[v]`), then the function should sort each vertex's neighbor list in ascending ID order and remove duplicates. Unvisited `Vertex` IDs should go into the BFS queue using `shortestPathBFS` by checking each neighbor of the current vertex in ascending order and pushing newly discovered nodes to the back of the queue. When a parent is recorded, `shortestPathBFS` should save the discovering vertex (`current`) into `parent[neighbor]` upon first discovery. Saving which vertex was visited before the new node allows the program to trace the shortest path backward from goal to start once the search finishes. The DFS call should return to the previous caller (the parent vertex's recursive frame on the call stack) when a branch ends, resuming that parent's loop at its next unvisited neighbor inside `depthFirstOrder` (via `dfsHelper`).

### Predictions & Traces
**Campus Adjacency List (`A=0, B=1, C=2, D=3, E=4, F=5`):**
* `A`: `[B, C]`
* `B`: `[A, D]`
* `C`: `[A, E]`
* `D`: `[B, E]`
* `E`: `[C, D, F]`
* `F`: `[E]`

### Predicted Outputs from `A`
* **BFS Shortest Path (`A` to `F`):** `A -> C -> E -> F` (3 walkways)
* **DFS Visit Order (from `A`):** `A, B, D, E, C, F`

### BFS Queue Trace (Searching `A` to `F`)
* **Start:** Enqueue `A`, mark `A` visited $\rightarrow$ Queue: `[A]`
* **After processing `A`:** Pop `A`; enqueue `B`, `C` (`parent[B] = A`, `parent[C] = A`) $\rightarrow$ Queue: `[B, C]`
* **After processing `B`:** Pop `B`; `A` is visited; enqueue `D` (`parent[D] = B`) $\rightarrow$ Queue: `[C, D]`
* **After processing `C`:** Pop `C`; `A` is visited; enqueue `E` (`parent[E] = C`) $\rightarrow$ Queue: `[D, E]`

### DFS Call Trace (Starting at `A`)
* **Call path:** `dfs(A)` $\rightarrow$ `dfs(B)` $\rightarrow$ `dfs(D)` $\rightarrow$ `dfs(E)` $\rightarrow$ `dfs(C)`
* **First call that finishes:** `dfs(C)` finishes first because both of its neighbors (`A` and `E`) are already visited.
* **Call that resumes:** `dfs(E)` resumes right after `dfs(C)` returns, skips `D` (visited), and calls `dfs(F)`.

## How to Compile
Using C++23
To compile the campus demonstration (`campus_search`): g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
To compile the student test suite (`student_tests`): g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests 

## How to Run
To run the campus demonstration:  ./campus_search
To run the student test suite:  ./student_tests

## Tests and Results

### 1. Graph Construction Tests (`testGraphConstruction`)

| Test Case | Input | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| Empty graph | `buildGraph(0, {})` | Empty adjacency list (`size == 0`) | Empty adjacency list (`size == 0`) | Pass |
| Deduplication, reverse edges, and isolated vertex | `buildGraph(5, {{3,1}, {1,3}, {1,3}, {0,2}, {2,0}})` | `0:[2]`, `1:[3]`, `2:[0]`, `3:[1]`, `4:[]` | `0:[2]`, `1:[3]`, `2:[0]`, `3:[1]`, `4:[]` | Pass |
| Original campus graph | `makeCampus(false, false)` (6 vertices, 6 walkways) | `A:[B,C]`, `B:[A,D]`, `C:[A,E]`, `D:[B,E]`, `E:[C,D,F]`, `F:[E]` | `A:[B,C]`, `B:[A,D]`, `C:[A,E]`, `D:[B,E]`, `E:[C,D,F]`, `F:[E]` | Pass |

### 2. Search Behavior & Graph Integrity Tests (`testSearchProperties`)

| Test Case | Input | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| DFS visits `D` before `C` | `depthFirstOrder(originalCampus, A)` | Index of `D` (`2`) < Index of `C` (`4`) | Index of `D` (`2`) < Index of `C` (`4`) | Pass |
| BFS shortest path selects `C` over `D` | `shortestPathBFS(originalCampus, A, F)` | `A -> C -> E -> F` (3 walkways; `D` excluded) | `A -> C -> E -> F` (3 walkways; `D` excluded) | Pass |
| Graph immutability after searches | `originalCampus` after running BFS and DFS | Adjacency rows for `A` and `E` remain unmodified | Adjacency rows for `A` and `E` remain unmodified | Pass |

### 3. Demo Cases (`testRequiredCampusCases`)

| Test Case | Input | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| Original campus, `A` to `F` (BFS) | `shortestPathBFS(original, A, F)` | `A -> C -> E -> F` (`{0, 2, 4, 5}`) | `A -> C -> E -> F` (`{0, 2, 4, 5}`) | Pass |
| Original campus, `A` to `F` (DFS) | `depthFirstOrder(original, A)` | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | Pass |
| Close `C-E`, `A` to `F` (BFS) | `shortestPathBFS(closedCE, A, F)` | `A -> B -> D -> E -> F` (`{0, 1, 3, 4, 5}`) | `A -> B -> D -> E -> F` (`{0, 1, 3, 4, 5}`) | Pass |
| Close `C-E`, `A` to `F` (DFS) | `depthFirstOrder(closedCE, A)` | `A, B, D, E, F, C` (`{0, 1, 3, 4, 5, 2}`) | `A, B, D, E, F, C` (`{0, 1, 3, 4, 5, 2}`) | Pass |
| Close `E-F`, `A` to `F` (BFS) | `shortestPathBFS(closedEF, A, F)` | Empty path (`{}`) | Empty path (`{}`) | Pass |
| Close `E-F`, `A` to `F` (DFS) | `depthFirstOrder(closedEF, A)` | `A, B, D, E, C` (`{0, 1, 3, 4, 2}`) | `A, B, D, E, C` (`{0, 1, 3, 4, 2}`) | Pass |
| Original campus, `A` to `A` (BFS) | `shortestPathBFS(original, A, A)` | `A` (`{0}`) | `A` (`{0}`) | Pass |
| Original campus, `A` to `A` (DFS) | `depthFirstOrder(original, A)` | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | Pass |

### 4. Changed-Input Case (`testChangedInputShortcutCase`)

| Test Case | Input | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| Added `A-E` shortcut, `A` to `F` (BFS) | `shortestPathBFS(modifiedCampus, A, F)` (7 vertices, `{A,E}` added, `G` isolated) | `A -> E -> F` (`{0, 4, 5}`, 2 walkways) | `A -> E -> F` (`{0, 4, 5}`, 2 walkways) | Pass |
| Added `A-E` shortcut, `A` to `F` (DFS) | `depthFirstOrder(modifiedCampus, A)` | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | Pass |
| Isolated building `G`, `A` to `G` (BFS) | `shortestPathBFS(modifiedCampus, A, G)` | Empty path (`{}`) | Empty path (`{}`) | Pass |
| Isolated building `G`, start at `G` (DFS) | `depthFirstOrder(modifiedCampus, G)` | `G` (`{6}`) | `G` (`{6}`) | Pass |

## Analysis Questions
### 1. Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?
When A is popped, it enqueues its unvisited neighbors in ascending order (B, then C), so the queue holds [B, C]. When B is popped next, its unvisited neighbor D is pushed to the back of the FIFO queue, leaving the queue as [C, D]. Because C entered the queue earlier, it stays ahead of D. Since C is dequeued before D, BFS explores C's neighbors first. C discovers E while E is still unvisited, marks E as visited, and records C as E's parent. When D is later dequeued and inspects E, E is already marked visited, so D ignores E and does not overwrite its parent—ensuring the shortest 2-walkway route (A -> C -> E) is preserved rather than the 3-walkway route (A -> B -> D -> E).

### 2. What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?
C's adjacency list is [A, E]. By the time DFS reaches C (via A -> B -> D -> E -> C), both A and E are already marked true in visited. The for loop inside dfsHelper for C checks both neighbors, skips both because !visited[neighbor] is false, reaches the end of the function without making any further recursive calls, and returns (unwinds) from the call stack.

### 3. Give the time and auxiliary space bounds for your BFS and DFS, using V for vertices and E for edges. Account for visited state, the queue or recursive stack, and the returned vector.
#### BFS Time Complexity:
Initializing visited and parent takes O(V) time. Each reachable vertex is enqueued and dequeued at most once taking O(V), and each undirected edge is inspected at most twice, once from each endpoint taking O(E). Reconstructing and reversing path takes at most O(V).
#### BFS Auxiliary Space Complexity:
The visited state of size V takes O(V). parent record of size V takes O(V). The Queue holds at most V vertices at any time, takes O(V). The returned path vector contains at most V vertices (a simple path has at most (V-1) edges), takes O(V). Combining all auxiliary structures gives O(V).
#### DFS Time Complexity:
Initializing visited takes O(V) time. dfsHelper is called at most once per reachable vertex, taking O(V), and inside those calls, the loop iterates over each vertex's adjacency list once, checking each undirected edge at most twice, taking O(E).
#### DFS Auxiliary Space Complexity:
The visited state of size V takes O(V). The recursive call stack, in worst case, reaches a depth of V, taking O(V). The returned order vector stores at most V reachable vertices, taking O(V). Combining all auxiliary structures gives O(V) auxiliary space.

## AI Use
Gemini was used to troubleshoot local compiler flag errors in VS Code, verify BFS/DFS traversal traces and complexity bounds, and structure the `README.md` documentation tables. All generated code and explanations were reviewed, compiled, and tested locally against the required campus scenarios to ensure accuracy.
