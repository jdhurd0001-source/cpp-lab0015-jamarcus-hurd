#include "project/graph.h"

#include <algorithm>
#include <functional>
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
    if (adjacency_.find(vertex) != adjacency_.end()) {
        return false;
    }
    adjacency_[vertex] = {};
    return true;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    if (adjacency_.find(from) == adjacency_.end()) {
        adjacency_[from] = {};
    }
    if (adjacency_.find(to) == adjacency_.end()) {
        adjacency_[to] = {};
    }

    auto& neighbors = adjacency_[from];
    if (std::find(neighbors.begin(), neighbors.end(), to) != neighbors.end()) {
        return false;
    }

    neighbors.push_back(to);
    std::sort(neighbors.begin(), neighbors.end());
    weights_[{from, to}] = weight;
    return true;
}

bool Graph::removeVertex(const Vertex& vertex) {
    auto vertexIt = adjacency_.find(vertex);
    if (vertexIt == adjacency_.end()) {
        return false;
    }

    for (auto& [source, neighbors] : adjacency_) {
        neighbors.erase(std::remove(neighbors.begin(), neighbors.end(), vertex), neighbors.end());
        if (source != vertex) {
            for (auto weightIt = weights_.begin(); weightIt != weights_.end();) {
                if (weightIt->first.first == source && weightIt->first.second == vertex) {
                    weightIt = weights_.erase(weightIt);
                } else {
                    ++weightIt;
                }
            }
        }
    }

    adjacency_.erase(vertexIt);

    for (auto weightIt = weights_.begin(); weightIt != weights_.end();) {
        if (weightIt->first.first == vertex || weightIt->first.second == vertex) {
            weightIt = weights_.erase(weightIt);
        } else {
            ++weightIt;
        }
    }

    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end()) {
        return false;
    }

    auto& neighbors = fromIt->second;
    auto neighborIt = std::find(neighbors.begin(), neighbors.end(), to);
    if (neighborIt == neighbors.end()) {
        return false;
    }

    neighbors.erase(neighborIt);
    weights_.erase({from, to});
    return true;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex) != adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    auto fromIt = adjacency_.find(from);
    if (fromIt == adjacency_.end()) {
        return false;
    }
    return std::find(fromIt->second.begin(), fromIt->second.end(), to) != fromIt->second.end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    auto vertexIt = adjacency_.find(vertex);
    if (vertexIt == adjacency_.end()) {
        return {};
    }

    std::vector<Vertex> result = vertexIt->second;
    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto weightIt = weights_.find({from, to});
    if (weightIt == weights_.end()) {
        throw std::logic_error("Edge does not exist");
    }
    return weightIt->second;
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
    if (adjacency_.find(start) == adjacency_.end()) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> pending;

    visited.insert(start);
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.front();
        pending.pop();
        result.push_back(current);

        auto nextVertices = neighbors(current);
        for (const Vertex& next : nextVertices) {
            if (visited.insert(next).second) {
                pending.push(next);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (adjacency_.find(start) == adjacency_.end()) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> pending;
    pending.push(start);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();

        if (!visited.insert(current).second) {
            continue;
        }

        result.push_back(current);
        auto nextVertices = neighbors(current);
        for (auto it = nextVertices.rbegin(); it != nextVertices.rend(); ++it) {
            if (visited.find(*it) == visited.end()) {
                pending.push(*it);
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return false;
    }

    std::unordered_set<Vertex> visited;
    std::stack<Vertex> pending;
    pending.push(from);

    while (!pending.empty()) {
        Vertex current = pending.top();
        pending.pop();
        if (current == to) {
            return true;
        }
        if (!visited.insert(current).second) {
            continue;
        }

        for (const Vertex& next : neighbors(current)) {
            if (visited.find(next) == visited.end()) {
                pending.push(next);
            }
        }
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (adjacency_.find(from) == adjacency_.end() || adjacency_.find(to) == adjacency_.end()) {
        return {};
    }
    if (from == to) {
        return {from};
    }

    bool hasNegativeWeight = false;
    for (const auto& weightEntry : weights_) {
        if (weightEntry.second < 0) {
            hasNegativeWeight = true;
            break;
        }
    }

    std::unordered_map<Vertex, long long> distances;
    std::unordered_map<Vertex, Vertex> predecessor;
    std::unordered_set<Vertex> settled;

    if (!hasNegativeWeight) {
        const long long infinity = std::numeric_limits<long long>::max() / 4;
        for (const Vertex& vertex : vertices()) {
            distances[vertex] = infinity;
        }
        distances[from] = 0;

        using QueueEntry = std::pair<long long, Vertex>;
        std::priority_queue<QueueEntry, std::vector<QueueEntry>, std::greater<QueueEntry>> pending;
        pending.emplace(0, from);

        while (!pending.empty()) {
            auto [currentDistance, current] = pending.top();
            pending.pop();

            if (settled.find(current) != settled.end()) {
                continue;
            }
            settled.insert(current);

            if (current == to) {
                break;
            }

            for (const Vertex& next : neighbors(current)) {
                long long candidate = currentDistance + weight(current, next);
                if (candidate < distances[next]) {
                    distances[next] = candidate;
                    predecessor[next] = current;
                    pending.emplace(candidate, next);
                }
            }
        }

        if (distances.find(to) == distances.end() ||
            distances[to] == std::numeric_limits<long long>::max() / 4) {
            return {};
        }
    } else {
        const long long infinity = std::numeric_limits<long long>::max() / 4;
        std::vector<Vertex> allVertices = vertices();
        for (const Vertex& vertex : allVertices) {
            distances[vertex] = infinity;
        }
        distances[from] = 0;

        for (std::size_t iteration = 0; iteration + 1 < allVertices.size(); ++iteration) {
            bool changed = false;
            for (const auto& [edgeFrom, edgeTo] : edges()) {
                auto distanceIt = distances.find(edgeFrom);
                if (distanceIt == distances.end() || distanceIt->second == infinity) {
                    continue;
                }

                long long candidate = distanceIt->second + weight(edgeFrom, edgeTo);
                if (candidate < distances[edgeTo]) {
                    distances[edgeTo] = candidate;
                    predecessor[edgeTo] = edgeFrom;
                    changed = true;
                }
            }
            if (!changed) {
                break;
            }
        }

        for (const auto& [edgeFrom, edgeTo] : edges()) {
            auto distanceIt = distances.find(edgeFrom);
            if (distanceIt != distances.end() && distanceIt->second != infinity) {
                if (distanceIt->second + weight(edgeFrom, edgeTo) < distances[edgeTo]) {
                    return {};
                }
            }
        }

        if (distances.find(to) == distances.end() || distances[to] == infinity) {
            return {};
        }
    }

    std::vector<Vertex> path;
    for (Vertex current = to;;) {
        path.push_back(current);
        if (current == from) {
            break;
        }
        auto predecessorIt = predecessor.find(current);
        if (predecessorIt == predecessor.end()) {
            return {};
        }
        current = predecessorIt->second;
    }

    std::reverse(path.begin(), path.end());
    return path;
}
