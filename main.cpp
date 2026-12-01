#include "GraphSearch.h"
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

constexpr std::string_view labels = "ABCDEF";
constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;

Graph buildCampus(bool closeCE = false, bool closeEF = false) {
    std::vector<Edge> walkways = {
        {A, B}, {A, C}, {B, D}, {D, E}
    };

    if (!closeCE) {
        walkways.push_back({C, E});
    }
    if (!closeEF) {
        walkways.push_back({E, F});
    }

    return buildGraph(labels.size(), walkways);
}

void runCase(const std::string& caseName, const Graph& campus, Vertex start, Vertex goal) {
    std::vector<Vertex> bfsPath = shortestPathBFS(campus, start, goal);
    std::vector<Vertex> dfsOrder = depthFirstOrder(campus, start);

    std::cout << "Case: " << caseName << "\n";

    // Print BFS Path
    std::cout << "  BFS path:  ";
    if (bfsPath.empty()) {
        std::cout << "Empty path\n";
    } else {
        for (std::size_t i = 0; i < bfsPath.size(); ++i) {
            std::cout << labels[bfsPath[i]];
            if (i + 1 < bfsPath.size()) {
                std::cout << " -> ";
            }
        }
        std::size_t walkways = bfsPath.size() - 1;
        std::cout << " (" << walkways << (walkways == 1 ? " walkway" : " walkways") << ")\n";
    }

    // Print DFS Order
    std::cout << "  DFS order: ";
    for (std::size_t i = 0; i < dfsOrder.size(); ++i) {
        std::cout << labels[dfsOrder[i]];
        if (i + 1 < dfsOrder.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n\n";
}

int main() {
    Graph originalCampus = buildCampus(false, false);
    Graph closedCECampus = buildCampus(true, false);
    Graph closedEFCampus = buildCampus(false, true);

    runCase("Original campus, A to F", originalCampus, A, F);
    runCase("Close C-E in both directions, A to F", closedCECampus, A, F);
    runCase("Close E-F in the original campus, A to F", closedEFCampus, A, F);
    runCase("Original campus, A to A", originalCampus, A, A);

    return 0;
}