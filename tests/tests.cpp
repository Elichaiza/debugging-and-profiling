#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "graph.hpp"
#include "singleton.hpp"

#include <algorithm>
#include <map>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

using Edges = std::vector<std::pair<int, int>>;

Graph make(int vertices, const Edges& edges) {
    Graph graph(vertices);
    for (const auto& [v, w] : edges) graph.addEdge(v, w);
    return graph;
}

// A circuit is right if it closes and uses exactly the given edges, each one once
bool usesEveryEdgeOnce(const std::vector<int>& circuit, const Edges& edges) {
    if (circuit.size() != edges.size() + 1 || circuit.front() != circuit.back()) return false;
    std::map<std::pair<int, int>, int> left;
    for (const auto& [v, w] : edges) ++left[std::minmax(v, w)];
    for (std::size_t i = 1; i < circuit.size(); ++i) {
        if (--left[std::minmax(circuit[i - 1], circuit[i])] < 0) return false;
    }
    return true;
}

class Counter : public Singleton<Counter> {
    friend class Singleton<Counter>;
    Counter() { ++created; }

public:
    static inline int created = 0;
};

} // namespace

TEST_CASE("A triangle has a circuit, and asking twice gives the same answer") {
    const Graph graph = make(3, {{0, 1}, {1, 2}, {2, 0}});
    const std::vector<int> circuit = graph.findEulerianCircuit();
    CHECK(usesEveryEdgeOnce(circuit, {{0, 1}, {1, 2}, {2, 0}}));
    CHECK(graph.findEulerianCircuit() == circuit);
}

TEST_CASE("Two edges between the same vertices are both used") {
    const Edges edges = {{0, 1}, {0, 1}};
    CHECK(usesEveryEdgeOnce(make(2, edges).findEulerianCircuit(), edges));
}

TEST_CASE("Edges from a vertex to itself are used") {
    const Edges edges = {{0, 0}, {0, 0}, {0, 1}, {1, 0}};
    CHECK(usesEveryEdgeOnce(make(2, edges).findEulerianCircuit(), edges));
}

TEST_CASE("The circuit does not have to pass through vertex 0") {
    const Edges edges = {{1, 2}, {2, 3}, {3, 1}};
    CHECK(usesEveryEdgeOnce(make(4, edges).findEulerianCircuit(), edges));
}

TEST_CASE("Graphs without a circuit") {
    CHECK(make(3, {{0, 1}, {1, 2}}).findEulerianCircuit().empty()); // odd degrees
    const Graph separate = make(6, {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 3}});
    CHECK_FALSE(separate.isConnected());
    CHECK(separate.findEulerianCircuit().empty());
}

TEST_CASE("Invalid input") {
    CHECK_THROWS_AS(Graph(0), std::invalid_argument);
    Graph graph(2);
    CHECK_THROWS_AS(graph.addEdge(0, 2), std::out_of_range);
    CHECK_THROWS_AS(graph.addEdge(-1, 0), std::out_of_range);
    CHECK(graph.degree(0) == 0); // a refused edge leaves nothing behind
}

TEST_CASE("Random closed walks always have a circuit") {
    std::mt19937 random(1);
    for (int round = 0; round < 300; ++round) {
        const int vertices = 1 + static_cast<int>(random() % 8);
        const int length = 1 + static_cast<int>(random() % 20);
        std::vector<int> walk(length);
        for (int& v : walk) v = static_cast<int>(random() % vertices);
        Edges edges;
        for (int i = 0; i < length; ++i) edges.push_back({walk[i], walk[(i + 1) % length]});
        std::shuffle(edges.begin(), edges.end(), random);
        CHECK(usesEveryEdgeOnce(make(vertices, edges).findEulerianCircuit(), edges));
    }
}

TEST_CASE("Many threads get one instance") {
    constexpr int THREADS = 32;
    pthread_t threads[THREADS];
    void* instances[THREADS];
    for (pthread_t& thread : threads) {
        REQUIRE(pthread_create(&thread, nullptr, [](void*) -> void* { return &Counter::getInstance(); }, nullptr) == 0);
    }
    for (int i = 0; i < THREADS; ++i) pthread_join(threads[i], &instances[i]);
    CHECK(Counter::created == 1);
    CHECK(std::all_of(instances, instances + THREADS, [](void* p) { return p == &Counter::getInstance(); }));
}

TEST_CASE("A guard unlocks at the end of its scope") {
    pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
    {
        Guard guard(mutex);
        CHECK(pthread_mutex_trylock(&mutex) != 0);
    }
    CHECK(pthread_mutex_trylock(&mutex) == 0);
    pthread_mutex_unlock(&mutex);
}
