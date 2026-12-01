#include "../GraphSearch.h"
#include <cassert>
#include <iostream>
#include <vector>

namespace {

constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;

Graph makeCampus(bool closeCE = false, bool closeEF = false) {
    std::vector<Edge> walkways = {
        {A, B}, {A, C}, {B, D}, {D, E}
    };
    if (!closeCE) {
        walkways.push_back({C, E});
    }
    if (!closeEF) {
        walkways.push_back({E, F});
    }
    return buildGraph(6, walkways);
}

// 1. Check that graphs are constructed properly
void testGraphConstruction() {
    // Empty graph
    Graph emptyG = buildGraph(0, {});
    assert(emptyG.empty());

    // Isolated vertices, duplicate edges, and reverse-order edges
    Graph g = buildGraph(5, {
        {3, 1}, // reverse order
        {1, 3}, // duplicate in forward order
        {1, 3}, // repeated duplicate
        {0, 2},
        {2, 0}
        // vertex 4 is isolated
    });

    assert(g.size() == 5);
    assert((g[0] == std::vector<Vertex>{2}));
    assert((g[1] == std::vector<Vertex>{3}));
    assert((g[2] == std::vector<Vertex>{0}));
    assert((g[3] == std::vector<Vertex>{1}));
    assert(g[4].empty()); // isolated vertex row exists and is empty

    // Original campus adjacency list (sorted, bidirectional, unique)
    Graph campus = makeCampus();
    assert(campus.size() == 6);
    assert((campus[A] == std::vector<Vertex>{B, C}));
    assert((campus[B] == std::vector<Vertex>{A, D}));
    assert((campus[C] == std::vector<Vertex>{A, E}));
    assert((campus[D] == std::vector<Vertex>{B, E}));
    assert((campus[E] == std::vector<Vertex>{C, D, F}));
    assert((campus[F] == std::vector<Vertex>{E}));

    std::cout << "[PASS] testGraphConstruction\n";
}

// 2. Check that BFS and DFS traversal behaviors run properly
void testSearchProperties() {
    Graph campus = makeCampus();

    // DFS from A visits D before C (A -> B -> D -> E -> C -> F)
    std::vector<Vertex> dfs = depthFirstOrder(campus, A);
    std::size_t indexD = dfs.size();
    std::size_t indexC = dfs.size();
    for (std::size_t i = 0; i < dfs.size(); ++i) {
        if (dfs[i] == D) indexD = i;
        if (dfs[i] == C) indexC = i;
    }
    assert(indexD < indexC);

    // BFS shortest path from A to F takes C (3 walkways) rather than D (4 walkways)
    std::vector<Vertex> bfs = shortestPathBFS(campus, A, F);
    assert((bfs == std::vector<Vertex>{A, C, E, F}));

    // Verify D is not on the shortest path from A to F
    for (Vertex v : bfs) {
        assert(v != D);
    }

    // Input graph remains unchanged after searches
    assert((campus[A] == std::vector<Vertex>{B, C}));
    assert((campus[E] == std::vector<Vertex>{C, D, F}));

    std::cout << "[PASS] testSearchProperties\n";
}

// 3. Check all 4 required cases from main.cpp
void testRequiredCampusCases() {
    Graph original = makeCampus(false, false);
    Graph closedCE = makeCampus(true, false);
    Graph closedEF = makeCampus(false, true);

    // Case 1: Original campus, A to F
    assert((shortestPathBFS(original, A, F) == std::vector<Vertex>{A, C, E, F}));
    assert((depthFirstOrder(original, A) == std::vector<Vertex>{A, B, D, E, C, F}));

    // Case 2: Close C-E in both directions, A to F
    assert((shortestPathBFS(closedCE, A, F) == std::vector<Vertex>{A, B, D, E, F}));
    assert((depthFirstOrder(closedCE, A) == std::vector<Vertex>{A, B, D, E, F, C}));

    // Case 3: Close E-F in the original campus, A to F (F is unreachable)
    assert(shortestPathBFS(closedEF, A, F).empty());
    assert((depthFirstOrder(closedEF, A) == std::vector<Vertex>{A, B, D, E, C}));

    // Case 4: Original campus, A to A
    assert((shortestPathBFS(original, A, A) == std::vector<Vertex>{A}));
    assert((depthFirstOrder(original, A) == std::vector<Vertex>{A, B, D, E, C, F}));

    std::cout << "[PASS] testRequiredCampusCases\n";
}

// 4. Original changed-input case: adding a direct A-E tunnel shortcut
//    plus an isolated Annex building G (ID 6)
void testChangedInputShortcutCase() {
    constexpr Vertex G = 6; // Isolated building
    std::vector<Edge> modifiedWalkways = {
        {A, B}, {A, C}, {A, E}, // Added direct A-E shortcut
        {B, D}, {C, E}, {D, E}, {E, F}
    };
    Graph modifiedCampus = buildGraph(7, modifiedWalkways);

    // Shortest path from A to F shrinks from 3 walkways (A->C->E->F) to 2 walkways (A->E->F)
    assert((shortestPathBFS(modifiedCampus, A, F) == std::vector<Vertex>{A, E, F}));

    // DFS from A still explores B -> D -> E -> C -> F because B (1) < C (2) < E (4)
    assert((depthFirstOrder(modifiedCampus, A) == std::vector<Vertex>{A, B, D, E, C, F}));

    // Isolated building G is unreachable from A in both searches
    assert(shortestPathBFS(modifiedCampus, A, G).empty());
    assert((depthFirstOrder(modifiedCampus, G) == std::vector<Vertex>{G}));

    std::cout << "[PASS] testChangedInputShortcutCase\n";
}

} // namespace

int main() {
    testGraphConstruction();
    testSearchProperties();
    testRequiredCampusCases();
    testChangedInputShortcutCase();

    std::cout << "All student tests passed!\n";
    return 0;
}
