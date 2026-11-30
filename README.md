# CIS-277 Assignment 5: Campus Graph Search with BFS and DFS

## Student
Hana Sapunxhiu

## Design
Before coding or asking AI for an implementation, write an initial plan in your README. Describe how to turn a pair into two neighbor entries, what goes into the BFS queue, when you record a parent, and where the DFS call returns when a branch ends.

Draw the campus graph below and predict the BFS path and DFS order from A. Trace the BFS queue after processing A, B, and C. For DFS, show the first call that finishes and the call that resumes. Label these predictions separately from your program’s actual results.

Buildings   A B C D E F
IDs         0 1 2 3 4 5
Walkways    A-B, A-C, B-D, C-E, D-E, E-F

## How to Compile
From the project root directory using `g++` (C++17 or newer):
To compile the main program:  g++ -std=c++17 -Wall -Wextra TreeExplorer.cpp main.cpp -o tree_explorer;
To compile the student test suite:  g++ -std=c++17 -Wall -Wextra TreeExplorer.cpp tests/student_tests.cpp -o run_tests;

## How to Run
To run the main program:  ./tree_explorer
To run the student test suite:  ./run_tests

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

### 3. Required Campus Demo Cases (`testRequiredCampusCases`)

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

### 4. Original Changed-Input Case (`testChangedInputShortcutCase`)

| Test Case | Input | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- |
| Added `A-E` shortcut, `A` to `F` (BFS) | `shortestPathBFS(modifiedCampus, A, F)` (7 vertices, `{A,E}` added, `G` isolated) | `A -> E -> F` (`{0, 4, 5}`, 2 walkways) | `A -> E -> F` (`{0, 4, 5}`, 2 walkways) | Pass |
| Added `A-E` shortcut, `A` to `F` (DFS) | `depthFirstOrder(modifiedCampus, A)` | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | `A, B, D, E, C, F` (`{0, 1, 3, 4, 2, 5}`) | Pass |
| Isolated building `G`, `A` to `G` (BFS) | `shortestPathBFS(modifiedCampus, A, G)` | Empty path (`{}`) | Empty path (`{}`) | Pass |
| Isolated building `G`, start at `G` (DFS) | `depthFirstOrder(modifiedCampus, G)` | `G` (`{6}`) | `G` (`{6}`) | Pass |

## Analysis Questions
1. Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?
  A. After BFS processes B, it processes the next adjacent node to parent node A, which is C. Only after all nodes adjacent to A are processed, (B and C) does BFS move on to nodes adjacent to B. Because C is processed before D, BFS will visit nodes adjacent to C first.
2. What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?
3. Give the time and auxiliary space bounds for your BFS and DFS, using V for vertices and E for edges. Account for visited state, the queue or recursive stack, and the returned vector.


## AI Use
The functions in TreeNode.cpp were first written using the examples in canvas. The AI Gemini was used to check the work for any logic bugs or inconsistencies. Gemini also helped format main.cpp output and write student_tests.cpp, using assert() to test the conditions of the trees. It was mainly used to reinforce my understanding of the recursive helper functions needed in TreeNode.cpp.
