#include "graph.hpp"

#include <algorithm>
#include <stdexcept>

Graph::Graph(int vertices) {
    if (vertices <= 0) throw std::invalid_argument("A graph needs at least one vertex");
    adjacent.resize(vertices);
}

void Graph::addEdge(int v, int w) {
    adjacent.at(v); // checks both vertices before changing anything
    adjacent.at(w).push_back({v, edges});
    adjacent[v].push_back({w, edges});
    ++edges;
}

int Graph::degree(int v) const {
    return static_cast<int>(adjacent.at(v).size());
}

int Graph::firstVertexWithEdges() const {
    for (int v = 0; v < static_cast<int>(adjacent.size()); ++v) {
        if (!adjacent[v].empty()) return v;
    }
    return 0;
}

bool Graph::isConnected() const {
    std::vector<bool> visited(adjacent.size(), false);
    std::vector<int> waiting = {firstVertexWithEdges()};
    visited[waiting.back()] = true;
    while (!waiting.empty()) {
        const int v = waiting.back();
        waiting.pop_back();
        for (const Edge& edge : adjacent[v]) {
            if (visited[edge.to]) continue;
            visited[edge.to] = true;
            waiting.push_back(edge.to);
        }
    }
    for (std::size_t v = 0; v < adjacent.size(); ++v) {
        if (!visited[v] && !adjacent[v].empty()) return false;
    }
    return true;
}

bool Graph::hasEulerianCircuit() const {
    const bool allEven = std::all_of(adjacent.begin(), adjacent.end(),
                                     [](const std::vector<Edge>& list) { return list.size() % 2 == 0; });
    return allEven && isConnected();
}

// Hierholzer's algorithm: walk until stuck, then step back and add what was left out
std::vector<int> Graph::findEulerianCircuit() const {
    if (!hasEulerianCircuit()) return {};

    std::vector<bool> used(edges, false);
    std::vector<std::size_t> next(adjacent.size(), 0); // the first edge of each vertex not checked yet
    std::vector<int> path = {firstVertexWithEdges()};
    std::vector<int> circuit;
    while (!path.empty()) {
        const int v = path.back();
        while (next[v] < adjacent[v].size() && used[adjacent[v][next[v]].id]) ++next[v];
        if (next[v] == adjacent[v].size()) {
            circuit.push_back(v);
            path.pop_back();
        } else {
            const Edge edge = adjacent[v][next[v]];
            used[edge.id] = true;
            path.push_back(edge.to);
        }
    }
    return circuit;
}
