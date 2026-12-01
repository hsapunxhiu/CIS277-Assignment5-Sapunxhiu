#include "GraphSearch.h"
#include <algorithm>
#include <queue>

namespace {
void dfsHelper(const Graph& graph, Vertex current, std::vector<bool>& visited, std::vector<Vertex>& order) {
    visited[current] = true;
    order.push_back(current);

    for (Vertex neighbor : graph[current]) {
        if (!visited[neighbor]) {
            dfsHelper(graph, neighbor, visited, order);
        }
    }
}
} // namespace

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges) {
    Graph adjList(vertexCount);

    for (const auto& [u, v] : edges) {
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    for (auto& neighbors : adjList) {
        std::sort(neighbors.begin(), neighbors.end());
        auto last = std::unique(neighbors.begin(), neighbors.end());
        neighbors.erase(last, neighbors.end());
    }

    return adjList;
}

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal) {
    if (graph.empty()) {
        return {};
    }
    if (start == goal) {
        return {start};
    }

    const std::size_t n = graph.size();
    std::vector<bool> visited(n, false);
    std::vector<Vertex> parent(n, n); // Use n as an invalid/unset sentinel
    std::queue<Vertex> q;

    visited[start] = true;
    q.push(start);

    bool found = false;
    while (!q.empty() && !found) {
        Vertex current = q.front();
        q.pop();

        for (Vertex neighbor : graph[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                if (neighbor == goal) {
                    found = true;
                    break;
                }
                q.push(neighbor);
            }
        }
    }

    if (!found) {
        return {};
    }

    std::vector<Vertex> path;
    for (Vertex at = goal; at != n; at = parent[at]) {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end());
    return path;
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start) {
    if (graph.empty()) {
        return {};
    }

    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> order;
    dfsHelper(graph, start, visited, order);
    return order;
}