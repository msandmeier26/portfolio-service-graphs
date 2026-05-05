// graph_base.hpp
#pragma once

#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <stdexcept>
#include <variant>
#include <algorithm>
#include <iostream>
#include "node_data.hpp"


template <typename NodeId, 
          typename Weight = double,
          typename NodeData = std::monostate>
class GraphBase {
public:
    struct Edge {
        NodeId to;
        Weight weight;
    };

    void add_node(const NodeId& id, NodeData data = {}) {
        if (nodes_.contains(id)) {
            throw std::invalid_argument("Node already exists");
        }
        nodes_[id] = std::move(data);
        adjacency_[id];  // create empty adjacency entry
    }

    void remove_node(const NodeId& id) {
        if (!nodes_.contains(id)) {
            throw std::invalid_argument("Node does not exist");
        }
        // Remove the node
        nodes_.erase(id);
        adjacency_.erase(id);
        // Remove all edges *into* this node from other nodes' adjacency lists
        for (auto& [other_id, edges] : adjacency_) {
            edges.erase(
                std::remove_if(edges.begin(), edges.end(),
                            [&](const Edge& e) { return e.to == id; }),
                edges.end()
            );
        }
    }

    void add_directed_edge(const NodeId& from, const NodeId& to, Weight w = {}) {
        if (!nodes_.contains(from) || !nodes_.contains(to)) {
            throw std::invalid_argument("Edge endpoint missing");
        }
        adjacency_[from].push_back({to, w});
    }

    void remove_directed_edge(const NodeId& from, const NodeId& to) {
        if (!nodes_.contains(from)) {
            throw std::invalid_argument("Source node missing");
        }
        auto& edges = adjacency_.at(from);
        edges.erase(
            std::remove_if(edges.begin(), edges.end(),
                        [&](const Edge& e) { return e.to == to; }),
            edges.end()
        );
    }

    bool has_node(const NodeId& id) const {
        return nodes_.contains(id);
    }

    bool has_directed_edge(const NodeId& from, const NodeId& to) const {
        if (!nodes_.contains(from)) return false;
        const auto& edges = adjacency_.at(from);
        for (const auto& e : edges) {
            if (e.to == to) return true;
        }
        return false;
    }

    // Acts as both getter and setter
    NodeData& node_data(const NodeId& id) {
        return nodes_.at(id);
    }

    const NodeData& node_data(const NodeId& id) const {
        return nodes_.at(id);
    }

    const std::vector<Edge>& neighbors(const NodeId& id) const {
        return adjacency_.at(id);
    }

    size_t num_nodes() const { return nodes_.size(); }

    // Iteration over all node ids
    auto begin() const { return nodes_.begin(); }
    auto end() const { return nodes_.end(); }

    void print_graph() const;

private:
    std::unordered_map<NodeId, NodeData> nodes_;
    std::unordered_map<NodeId, std::vector<Edge>> adjacency_;
};


template <typename NodeId, typename Weight, typename NodeData>
void GraphBase<NodeId, Weight, NodeData>::print_graph() const {
    std::cout << "Graph with " << nodes_.size() << " nodes:\n";
    for (const auto& [id, data] : nodes_) {
        std::cout << "  " << id << " [data: " << data << "] -> ";
        const auto& edges = adjacency_.at(id);
        for (const auto& e : edges) {
            std::cout << "(" << e.to << ", w=" << e.weight << ") ";
        }
        std::cout << "\n";
    }
}

