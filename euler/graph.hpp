#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>

// An undirected graph. It may have several edges between two vertices, and edges from a vertex to itself.
class Graph {
public:
    explicit Graph(int vertices);

    void addEdge(int v, int w); // throws std::out_of_range for a vertex that does not exist
    int degree(int v) const;

    // True if all the edges are in one connected part. Vertices without edges do not matter.
    bool isConnected() const;
    bool hasEulerianCircuit() const;

    // The vertices of a circuit that uses every edge once, or an empty vector if there is none
    std::vector<int> findEulerianCircuit() const;

private:
    struct Edge {
        int to;
        int id; // the same edge has the same id on both of its sides
    };

    int firstVertexWithEdges() const; // 0 if there are no edges

    std::vector<std::vector<Edge>> adjacent;
    int edges = 0;
};

#endif
