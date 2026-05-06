// graph_generator.hpp
#pragma once

#include "directed_graph.hpp"
#include "undirected_graph.hpp"
#include <random>
#include <vector>


// ============================================================================
// Section 1: Curated example graphs
// ============================================================================

template <typename Graph>
void make_example_triangle(Graph& G) {
    G.add_node(0); G.add_node(1); G.add_node(2);
    G.add_edge(0, 1, 1);
    G.add_edge(1, 2, 1);
    G.add_edge(2, 0, 1);
}

// Add more curated examples here:
// make_example_path
// make_example_grid
// make_example_complete
// make_example_cycle
// make_example_tree


// ============================================================================
// Section 2: Random graph generators (RNG passed explicitly)
// ============================================================================

template <typename Graph>
void random_connected_graph(Graph& G, int num_nodes,
                             double extra_edge_prob, std::mt19937& rng) {
    // ...
}

// Add more random generators here:
// random_sparse_graph
// random_dense_graph
// random_tree
// random_dag


// ============================================================================
// Section 3: From-list generators (caller provides node ids)
// ============================================================================

template <typename Graph, typename NodeIdRange>
void random_graph_from_nodes(Graph& G, const NodeIdRange& node_ids,
                              double edge_prob, std::mt19937& rng) {
    // ...
}

// Add more from-list generators here as needed