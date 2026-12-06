#include <iostream>
#include <vector>

#include "project/graph.h"

int main() {
    Graph graph;
    graph.addVertex("A");
    graph.addVertex("B");
    graph.addVertex("C");
    graph.addVertex("D");

    graph.addEdge("A", "B", 4);
    graph.addEdge("A", "C", 2);
    graph.addEdge("B", "C", 5);
    graph.addEdge("B", "D", 10);
    graph.addEdge("C", "D", 3);

    std::cout << "Vertices: ";
    for (const auto& vertex : graph.vertices()) {
        std::cout << vertex << " ";
    }
    std::cout << "\n";

    std::cout << "BFS from A: ";
    for (const auto& vertex : graph.bfs("A")) {
        std::cout << vertex << " ";
    }
    std::cout << "\n";

    std::cout << "Shortest path A to D: ";
    for (const auto& vertex : graph.shortestPath("A", "D")) {
        std::cout << vertex << " ";
    }
    std::cout << "\n";

    return 0;
}
