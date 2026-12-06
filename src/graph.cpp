#include "project/graph.h"

#include <algorithm>
#include <limits>
#include <queue>
#include <stack>
#include <unordered_set>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(vertex, std::vector<Vertex>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (containsEdge(from, to)) {
        return false;
    }
    // Dijkstra's shortest-path algorithm requires nonnegative edge weights.
    if (weight < 0) {
        throw std::invalid_argument("Edge weights must be nonnegative");
    }
    addVertex(from);
    addVertex(to);
    adjacency_.at(from).push_back(to);
    weights_.emplace(std::make_pair(from, to), weight);
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (adjacency_.erase(vertex) == 0) {
        return false;
    }
    for (auto& entry : adjacency_) {
        auto& adjacent = entry.second;
        adjacent.erase(std::remove(adjacent.begin(), adjacent.end(), vertex), adjacent.end());
    }
    for (auto it = weights_.begin(); it != weights_.end();) {
        if (it->first.first == vertex || it->first.second == vertex) {
            it = weights_.erase(it);
        } else {
            ++it;
        }
    }
    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (weights_.erase({from, to}) == 0) {
        return false;
    }
    auto& adjacent = adjacency_.at(from);
    adjacent.erase(std::remove(adjacent.begin(), adjacent.end(), to), adjacent.end());
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    return weights_.find({from, to}) != weights_.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    const auto it = adjacency_.find(vertex);
    return it == adjacency_.end() ? std::vector<Vertex>{} : it->second;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    const auto it = weights_.find({from, to});
    if (it == weights_.end()) {
        throw std::out_of_range("Edge not found");
    }
    return it->second;
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;
    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;
    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }
    std::vector<Vertex> result;
    std::queue<Vertex> pending;
    std::unordered_set<Vertex> visited{start};
    pending.push(start);
    while (!pending.empty()) {
        const Vertex current = pending.front();
        pending.pop();
        result.push_back(current);
        for (const auto& next : adjacency_.at(current)) {
            if (visited.insert(next).second) {
                pending.push(next);
            }
        }
    }
    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }
    std::vector<Vertex> result;
    std::stack<Vertex> pending;
    std::unordered_set<Vertex> visited;
    pending.push(start);
    while (!pending.empty()) {
        const Vertex current = pending.top();
        pending.pop();
        if (!visited.insert(current).second) {
            continue;
        }
        result.push_back(current);
        const auto& adjacent = adjacency_.at(current);
        // Reverse the push order to explore the first inserted edge first.
        for (auto it = adjacent.rbegin(); it != adjacent.rend(); ++it) {
            if (visited.find(*it) == visited.end()) {
                pending.push(*it);
            }
        }
    }
    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    const auto reachable = bfs(from);
    return std::find(reachable.begin(), reachable.end(), to) != reachable.end();
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }
    using Candidate = std::pair<long long, Vertex>;
    std::priority_queue<Candidate, std::vector<Candidate>, std::greater<Candidate>> pending;
    std::unordered_map<Vertex, long long> distance;
    std::unordered_map<Vertex, Vertex> previous;
    for (const auto& entry : adjacency_) {
        distance[entry.first] = std::numeric_limits<long long>::max();
    }
    distance[from] = 0;
    pending.push({0, from});
    while (!pending.empty()) {
        const auto [cost, current] = pending.top();
        pending.pop();
        if (cost != distance.at(current)) {
            continue; // Ignore an outdated route.
        }
        if (current == to) {
            break;
        }
        for (const auto& next : adjacency_.at(current)) {
            const long long candidate = cost + weight(current, next);
            if (candidate < distance.at(next)) {
                distance[next] = candidate;
                previous[next] = current;
                pending.push({candidate, next});
            }
        }
    }
    if (distance.at(to) == std::numeric_limits<long long>::max()) {
        return {};
    }
    std::vector<Vertex> path;
    Vertex current = to;
    while (true) {
        path.push_back(current);
        if (current == from) {
            break;
        }
        current = previous.at(current);
    }
    std::reverse(path.begin(), path.end());
    return path;
}
