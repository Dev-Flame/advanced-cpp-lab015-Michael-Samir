#pragma once

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class Graph {
public:
    using Vertex = std::string;
    using AdjList = std::unordered_map<Vertex, std::vector<Vertex>>;

    Graph();

    bool empty() const noexcept;
    std::size_t vertexCount() const noexcept;
    std::size_t edgeCount() const noexcept;

    bool addVertex(const Vertex& vertex);
    bool addEdge(const Vertex& from, const Vertex& to, int weight = 1);
    bool removeVertex(const Vertex& vertex);
    bool removeEdge(const Vertex& from, const Vertex& to);

    bool containsVertex(const Vertex& vertex) const;
    bool containsEdge(const Vertex& from, const Vertex& to) const;
    std::vector<Vertex> neighbors(const Vertex& vertex) const;
    int weight(const Vertex& from, const Vertex& to) const;

    std::vector<Vertex> vertices() const;
    std::vector<std::pair<Vertex, Vertex>> edges() const;

    std::vector<Vertex> bfs(const Vertex& start) const;
    std::vector<Vertex> dfs(const Vertex& start) const;
    bool hasPath(const Vertex& from, const Vertex& to) const;
    std::vector<Vertex> shortestPath(const Vertex& from, const Vertex& to) const;

private:
    struct PairHash {
        std::size_t operator()(const std::pair<Vertex, Vertex>& p) const noexcept {
            std::size_t h1 = std::hash<std::string>{}(p.first);
            std::size_t h2 = std::hash<std::string>{}(p.second);
            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };

    AdjList adjacency_;
    std::unordered_map<std::pair<Vertex, Vertex>, int, PairHash> weights_;
};
