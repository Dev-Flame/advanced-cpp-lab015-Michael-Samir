#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include "project/graph.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

TEST_CASE("Graph starts empty") {
    Graph graph;
    REQUIRE(graph.empty());
    REQUIRE(graph.vertexCount() == 0u);
    REQUIRE(graph.edgeCount() == 0u);
}

TEST_CASE("Graph can add vertices and edges") {
    Graph graph;
    REQUIRE(graph.addVertex("A"));
    REQUIRE(graph.addVertex("B"));
    REQUIRE(graph.addEdge("A", "B", 4));
    REQUIRE(graph.containsVertex("A"));
    REQUIRE(graph.containsVertex("B"));
    REQUIRE(graph.containsEdge("A", "B"));
    REQUIRE(graph.weight("A", "B") == 4);
    REQUIRE(graph.vertexCount() == 2u);
    REQUIRE(graph.edgeCount() == 1u);
}

TEST_CASE("Graph rejects duplicate vertices and edges") {
    Graph graph;
    REQUIRE(graph.addVertex("A"));
    REQUIRE_FALSE(graph.addVertex("A"));
    REQUIRE(graph.addEdge("A", "B", 2));
    REQUIRE_FALSE(graph.addEdge("A", "B", 9));
    REQUIRE(graph.edgeCount() == 1u);
}

TEST_CASE("Graph reports no path for disconnected nodes") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B", 3);

    REQUIRE_FALSE(graph.hasPath("A", "C"));
    REQUIRE(graph.shortestPath("A", "C").empty());
    REQUIRE_FALSE(graph.containsEdge("A", "C"));
}

TEST_CASE("Graph removeVertex cleans up all incident edges") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B", 5);
    graph.addEdge("B", "C", 7);

    REQUIRE(graph.removeVertex("B"));
    REQUIRE_FALSE(graph.containsVertex("B"));
    REQUIRE_FALSE(graph.containsEdge("A", "B"));
    REQUIRE_FALSE(graph.containsEdge("B", "C"));
    REQUIRE(graph.vertexCount() == 2u);
    REQUIRE(graph.edgeCount() == 0u);
}

TEST_CASE("Graph can remove vertices and edges") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B", 2);
    graph.addEdge("A", "C", 3);

    REQUIRE(graph.removeEdge("A", "B"));
    REQUIRE_FALSE(graph.containsEdge("A", "B"));
    REQUIRE(graph.removeVertex("C"));
    REQUIRE_FALSE(graph.containsVertex("C"));
}

TEST_CASE("Graph neighbors and vertex listing are correct") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");

    auto neighbors = graph.neighbors("A");
    REQUIRE(neighbors.size() == 2u);
    REQUIRE(std::count(neighbors.begin(), neighbors.end(), "B") == 1);
    REQUIRE(std::count(neighbors.begin(), neighbors.end(), "C") == 1);
    REQUIRE(graph.vertices() == std::vector<std::string>({"A", "B", "C"}));
}

TEST_CASE("Graph BFS and DFS return reachable vertices in a sensible order") {
    Graph graph;
    for (const auto& v : {"A", "B", "C", "D", "E"}) {
        graph.addVertex(v);
    }
    graph.addEdge("A", "B");
    graph.addEdge("A", "C");
    graph.addEdge("B", "D");
    graph.addEdge("C", "E");

    auto bfs = graph.bfs("A");
    auto dfs = graph.dfs("A");
    REQUIRE_FALSE(bfs.empty());
    REQUIRE_FALSE(dfs.empty());
    REQUIRE(std::find(bfs.begin(), bfs.end(), "D") != bfs.end());
    REQUIRE(std::find(dfs.begin(), dfs.end(), "E") != dfs.end());
}

TEST_CASE("Graph hasPath detects connectivity") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addEdge("A", "B");
    graph.addEdge("B", "C");

    REQUIRE(graph.hasPath("A", "C"));
    REQUIRE_FALSE(graph.hasPath("C", "A"));
    REQUIRE_FALSE(graph.hasPath("A", "Z"));
}

TEST_CASE("Graph shortest path returns a valid route") {
    Graph graph;
    for (const auto& v : {"A", "B", "C", "D"}) {
        graph.addVertex(v);
    }
    graph.addEdge("A", "B", 1);
    graph.addEdge("A", "C", 5);
    graph.addEdge("B", "D", 2);
    graph.addEdge("C", "D", 1);

    auto path = graph.shortestPath("A", "D");
    REQUIRE_FALSE(path.empty());
    REQUIRE(path.front() == "A");
    REQUIRE(path.back() == "D");
    REQUIRE((path.size() == 3u || path.size() == 2u));
}

TEST_CASE("Graph handles multiple edges and weighted paths") {
    Graph graph;
    for (const auto& v : {"A", "B", "C"}) {
        graph.addVertex(v);
    }
    graph.addEdge("A", "B", 4);
    graph.addEdge("A", "C", 2);
    graph.addEdge("B", "C", 1);

    REQUIRE(graph.weight("A", "C") == 2);
    REQUIRE(graph.weight("B", "C") == 1);
    REQUIRE(graph.hasPath("A", "C"));
    REQUIRE(graph.shortestPath("A", "C").size() == 2u);
}

TEST_CASE("Graph edge removal and vertex removal reject missing values") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");

    REQUIRE_FALSE(graph.removeEdge("A", "Z"));
    REQUIRE_FALSE(graph.removeVertex("Z"));
}

TEST_CASE("Graph duplicates in adjacency lists are prevented") {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addEdge("A", "B");
    graph.addEdge("A", "B");
    REQUIRE(graph.edgeCount() == 1u);
}

TEST_CASE("Graph vertices and edges remain consistent after complex operations") {
    Graph graph;
    for (const auto& v : {"A", "B", "C", "D", "E"}) {
        graph.addVertex(v);
    }
    graph.addEdge("A", "B", 2);
    graph.addEdge("B", "C", 3);
    graph.addEdge("C", "D", 4);
    graph.addEdge("D", "E", 5);
    graph.addEdge("A", "E", 10);

    REQUIRE(graph.vertexCount() == 5u);
    REQUIRE(graph.edgeCount() == 5u);
    REQUIRE(graph.hasPath("A", "E"));
    REQUIRE((graph.shortestPath("A", "E").size() == 2u || graph.shortestPath("A", "E").size() == 3u));
}

TEST_CASE("Graph shortest path minimizes weight rather than edge count") {
    Graph graph;
    graph.addEdge("A", "D", 20);
    graph.addEdge("A", "B", 2);
    graph.addEdge("B", "C", 0);
    graph.addEdge("C", "D", 3);
    graph.addEdge("D", "A", 1);
    REQUIRE(graph.shortestPath("A", "D") == std::vector<std::string>{"A", "B", "C", "D"});
    REQUIRE(graph.bfs("A") == std::vector<std::string>{"A", "D", "B", "C"});
    REQUIRE(graph.dfs("A") == std::vector<std::string>{"A", "D", "B", "C"});
    REQUIRE(graph.shortestPath("B", "B") == std::vector<std::string>{"B"});
    REQUIRE(graph.shortestPath("missing", "D").empty());
    REQUIRE(graph.bfs("missing").empty());
    REQUIRE(graph.dfs("missing").empty());
    REQUIRE_THROWS_AS(graph.addEdge("X", "Y", -1), std::invalid_argument);
    REQUIRE_FALSE(graph.containsVertex("X"));
}

TEST_CASE("Graph removes self-loops and incoming and outgoing weights") {
    Graph graph;
    graph.addEdge("A", "A", 0);
    graph.addEdge("A", "B", 4);
    graph.addEdge("B", "A", 5);
    graph.addEdge("C", "A", 6);
    REQUIRE_FALSE(graph.addEdge("A", "B", 99));
    REQUIRE(graph.weight("A", "B") == 4);
    REQUIRE(graph.removeVertex("A"));
    REQUIRE(graph.edgeCount() == 0);
    REQUIRE(graph.edges().empty());
    REQUIRE(graph.neighbors("B").empty());
    REQUIRE_THROWS_AS(graph.weight("B", "A"), std::out_of_range);
    REQUIRE(graph.addEdge("A", "B", 7));
    REQUIRE(graph.weight("A", "B") == 7);
}
