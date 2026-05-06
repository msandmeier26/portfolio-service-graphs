// src/bindings.cpp
// WASM bindings: exposes graph algorithms to JavaScript via embind.

#include <emscripten/bind.h>
#include <string>

#include "third_party/json.hpp"
#include "ds/directed_graph.hpp"
#include "ds/undirected_graph.hpp"
#include "algorithm/dfs.hpp"

using json = nlohmann::json;

// ===== Helpers: JSON <-> Graph =====

// Build a DirectedGraph from the request JSON.
DirectedGraph<std::string, double> build_directed_graph(const json& request) {
    DirectedGraph<std::string, double> g;

    for (const auto& vertex : request["vertices"]) {
        g.add_node(vertex.get<std::string>());
    }

    for (const auto& edge : request["edges"]) {
        g.add_edge(
            edge["from"].get<std::string>(),
            edge["to"].get<std::string>(),
            edge["weight"].get<double>()
        );
    }

    return g;
}

UndirectedGraph<std::string, double> build_undirected_graph(const json& request) {
    UndirectedGraph<std::string, double> g;

    for (const auto& vertex : request["vertices"]) {
        g.add_node(vertex.get<std::string>());
    }

    for (const auto& edge : request["edges"]) {
        g.add_edge(
            edge["from"].get<std::string>(),
            edge["to"].get<std::string>(),
            edge["weight"].get<double>()
        );
    }

    return g;
}

// Convert a DFSState to the response JSON shape.
json dfs_state_to_json(const DFSState<std::string>& state,
                       const std::string& start_vertex) {
    json response;

    response["visitOrder"] = state.visit_order;

    response["vertexTraces"] = json::object();
    for (const auto& [start, trace] : state.vertex_traces) {
        response["vertexTraces"][start] = trace;
    }

    response["edgeTraces"] = json::object();
    for (const auto& [start, edges] : state.edge_traces) {
        json edge_array = json::array();
        for (const auto& [from, to] : edges) {
            edge_array.push_back({
                {"from", from},
                {"to", to},
                {"weight", 1.0}
            });
        }
        response["edgeTraces"][start] = edge_array;
    }

    if (state.vertex_traces.contains(start_vertex)) {
        response["vertexStepsFromStart"] = state.vertex_traces.at(start_vertex);
    } else {
        response["vertexStepsFromStart"] = json::array();
    }

    if (state.edge_traces.contains(start_vertex)) {
        json edge_array = json::array();
        for (const auto& [from, to] : state.edge_traces.at(start_vertex)) {
            edge_array.push_back({
                {"from", from},
                {"to", to},
                {"weight", 1.0}
            });
        }
        response["edgeStepsFromStart"] = edge_array;
    } else {
        response["edgeStepsFromStart"] = json::array();
    }

    return response;
}

// ===== The exposed function =====

std::string runDFS(const std::string& request_json) {
    json request = json::parse(request_json);

    bool directed = request.value("directed", true);
    std::string start_vertex = request["startVertex"].get<std::string>();

    DFSState<std::string> state;

    if (directed) {
        auto g = build_directed_graph(request);
        state = DFS(g);
    } else {
        auto g = build_undirected_graph(request);
        state = DFS(g);
    }

    json response = dfs_state_to_json(state, start_vertex);
    return response.dump();
}

// ===== Bindings =====

EMSCRIPTEN_BINDINGS(graph_service) {
    emscripten::function("runDFS", &runDFS);
}