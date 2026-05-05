#include "ds/directed_graph.hpp"
#include "ds/undirected_graph.hpp"
#include "algorithm/dfs.hpp"
#include <iostream>
#include <string>
#include <tuple>

int main() {
    DirectedGraph<std::string, int> G;

    G.add_node("A");
    G.add_node("B");
    G.add_node("C");
    G.add_node("D");
    G.add_node("E");
    G.add_node("F");
    G.add_node("G");
    G.add_edge("A", "B", 1);
    G.add_edge("B", "C", 1);
    G.add_edge("C", "A", 1);
    G.add_edge("B", "F", 1);
    G.add_edge("C", "D", 1);
    G.add_edge("D", "E", 1);
    G.add_edge("E", "F", 1);
    G.add_edge("F", "G", 1);
    
    G.print_graph();

    DFSState<std::string> dfs_state_g = DFS(G);

    print_edge_traces(dfs_state_g);
    print_vertex_traces(dfs_state_g);
    print_visit_order(dfs_state_g);

    UndirectedGraph<std::string, int> H;

    H.add_node("A");
    H.add_node("B");
    H.add_node("C");
    H.add_node("D");
    H.add_node("E");
    H.add_node("F");
    H.add_node("G");
    H.add_edge("A", "B", 1);
    H.add_edge("B", "C", 1);
    H.add_edge("C", "A", 1);
    H.add_edge("B", "F", 1);
    H.add_edge("C", "D", 1);
    H.add_edge("D", "E", 1);
    H.add_edge("E", "F", 1);
    H.add_edge("F", "G", 1);

    H.print_graph();

    DFSState<std::string> dfs_state_h = DFS(H);

    print_edge_traces(dfs_state_h);
    print_vertex_traces(dfs_state_h);
    print_visit_order(dfs_state_h);

    return 0;
}