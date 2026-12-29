#include "graph.hpp"

#include <unistd.h>

#include <exception>
#include <iostream>
#include <random>
#include <string>

int main(int argc, char* argv[]) {
    int vertices = 0, edges = -1;
    unsigned seed = std::random_device{}();

    try {
        int option;
        while ((option = getopt(argc, argv, "v:e:s:")) != -1) {
            if (option == 'v') vertices = std::stoi(optarg);
            else if (option == 'e') edges = std::stoi(optarg);
            else if (option == 's') seed = static_cast<unsigned>(std::stoul(optarg));
            else vertices = 0;
        }
    } catch (const std::exception&) {
        vertices = 0;
    }
    if (vertices <= 0 || edges < 0) {
        std::cerr << "Usage: " << argv[0] << " -v <vertices> -e <edges> [-s <seed>]\n";
        return 1;
    }

    std::mt19937 random(seed);
    std::uniform_int_distribution<int> anyVertex(0, vertices - 1);
    Graph graph(vertices);
    for (int i = 0; i < edges; ++i) {
        const int v = anyVertex(random), w = anyVertex(random);
        graph.addEdge(v, w);
        std::cout << "Edge " << v << " - " << w << '\n';
    }

    const std::vector<int> circuit = graph.findEulerianCircuit();
    if (circuit.empty()) {
        std::cout << "No Eulerian circuit\n";
        return 0;
    }
    std::cout << "Eulerian circuit:";
    for (std::size_t i = 0; i < circuit.size(); ++i) std::cout << (i == 0 ? " " : " -> ") << circuit[i];
    std::cout << '\n';
}
