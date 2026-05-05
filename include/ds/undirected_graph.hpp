// undirected_graph.hpp
#pragma once

#include "graph_base.hpp"

template <typename NodeId, 
          typename Weight = double,
          typename NodeData = std::monostate>
class UndirectedGraph {
public:
    // Type alias so users can write DirectedGraph<...>::Edge naturally
    using Edge = typename GraphBase<NodeId, Weight, NodeData>::Edge;
    using NodeIdType = NodeId;

    void add_node(const NodeId& id, NodeData data = {}) {
        base_.add_node(id, std::move(data));
    }

    void remove_node(const NodeId& id) {
        base_.remove_node(id);
    }

    void add_edge(const NodeId& from, const NodeId& to, Weight w = {}) {
        base_.add_directed_edge(from, to, w);
        base_.add_directed_edge(to, from, w);
    }

    void remove_edge(const NodeId& from, const NodeId& to) {
        base_.remove_directed_edge(from, to);
    }

    bool has_node(const NodeId& id) const {
        return base_.has_node(id);
    }

    bool has_edge(const NodeId& from, const NodeId& to) const {
        return base_.has_directed_edge(from, to);
    }

    NodeData& node_data(const NodeId& id) {
        return base_.node_data(id);
    }

    const NodeData& node_data(const NodeId& id) const {
        return base_.node_data(id);
    }

    const std::vector<Edge>& neighbors(const NodeId& id) const {
        return base_.neighbors(id);
    }

    size_t num_nodes() const {
        return base_.num_nodes();
    }

    void print_graph() const { base_.print_graph(); }

    auto begin() const { return base_.begin(); }
    auto end() const { return base_.end(); }

private:
    GraphBase<NodeId, Weight, NodeData> base_;
};