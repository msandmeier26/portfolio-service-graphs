
#pragma once

//#include "ds/directed_graph.hpp"
//#include "ds/node_data.hpp"
#include <vector>
#include <unordered_set>
#include <map>


template <typename NodeId>
struct DFSState {    
    std::unordered_set<NodeId> visited;
    std::unordered_set<NodeId> visited_temp;
    std::vector<NodeId> visit_order;
    std::vector<NodeId> vertex_trace;
    std::map<NodeId, std::vector<NodeId>> vertex_traces;
    std::vector<std::pair<NodeId, NodeId>> edge_trace;
    std::map<NodeId, std::vector<std::pair<NodeId, NodeId>>> edge_traces;
    int time = 0;
};


template <typename Graph>
DFSState<typename Graph::NodeIdType> DFS(const Graph& G) {
    DFSState<typename Graph::NodeIdType> state;
    // reachability
    for (const auto& [id, _] : G) {
        if (!state.visited_temp.contains(id)) {
            DFS_visit_reachability(G, id, state);

            state.vertex_traces[id] = state.vertex_trace;
            state.vertex_trace.clear();
            state.edge_traces[id] = state.edge_trace;
            state.edge_trace.clear();
            state.visited_temp.clear();
        }
    }
    // standard DFS
    for (const auto& [id, _] : G) {
        if (!state.visited.contains(id)) {
            DFS_visit(G, id, state);
        }
    }
    return state;
}

template <typename Graph>
void DFS_visit_reachability(const Graph& G,
                             const typename Graph::NodeIdType& node,
                             DFSState<typename Graph::NodeIdType>& state) {
    state.visited_temp.insert(node);
    state.vertex_trace.push_back(node);
    
    for (const auto& edge : G.neighbors(node)) {
        if (!state.visited_temp.contains(edge.to)) {
            state.edge_trace.push_back({node, edge.to});
            DFS_visit_reachability(G, edge.to, state);
        }
    }
}

template <typename Graph>
void DFS_visit(const Graph& G,
               const typename Graph::NodeIdType& node,
               DFSState<typename Graph::NodeIdType>& state) {
    state.visited.insert(node);
    state.visit_order.push_back(node);
    
    for (const auto& edge : G.neighbors(node)) {
        if (!state.visited.contains(edge.to)) {
            DFS_visit(G, edge.to, state);
        }
    }
}

template <typename NodeId>
void print_vertex_traces(DFSState<NodeId>& state) {
    for (const auto& [id, vertex_trace] : state.vertex_traces) {
        std::cout << "Vertex trace from [" << id << "]: " << vertex_trace << "\n";
    }
}


// Edge consists of NodeId to, Weight weight
template <typename NodeId>
void print_edge_traces(DFSState<NodeId>& state) {
    for (const auto& [id, edge_trace] : state.edge_traces) {
        std::cout << "Edge trace from [" << id << "]: " << edge_trace << "\n";
    }
}


template <typename NodeId>
void print_visit_order(DFSState<NodeId>& state) {
    std::cout << "Visit Order: " << state.visit_order << "\n";
}