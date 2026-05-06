# portfolio-service-graphs

C++ graph algorithm library compiled to WebAssembly for use in the portfolio frontend.
Provides graph data structures (directed and undirected) and algorithms (currently DFS,
with more planned) accessible from JavaScript.

## What it produces

Two artifacts that get copied into the frontend's `public/wasm/` directory:

- `graph_service.js` — JavaScript loader (ES6 module)
- `graph_service.wasm` — compiled C++ module

The frontend imports the loader, calls into the WASM, and gets back a JSON response.

## Stack

- **C++20** — language
- **Emscripten** — compiles C++ to WebAssembly
- **embind** — exposes C++ functions to JavaScript
- **nlohmann/json** — JSON parsing and serialization (vendored as single header)
- **CMake** — build system

## Project structure

- `include/ds/` — graph data structures (`GraphBase`, `DirectedGraph`, `UndirectedGraph`,
  `node_data.hpp` for user-defined node data, `graph_constructor.hpp` for example/random
  graph generators)
- `include/algorithm/` — graph algorithms (`dfs.hpp`)
- `include/third_party/` — vendored single-header dependencies (`json.hpp`)
- `src/main.cpp` — native test program for local development
- `src/bindings.cpp` — WASM binding layer that exposes algorithms to JavaScript
- `CMakeLists.txt` — configures both native and WASM builds
- `build_wasm.sh` — builds WASM and copies artifacts to the frontend repo
- `tests/` — JS smoke tests against the built WASM module

## Building

### Native (for local development and testing)

    cmake -B build
    cmake --build build
    ./build/main_test

### WASM (for shipping to the frontend)

    emcmake cmake -B build-wasm
    cmake --build build-wasm

Outputs are at `build-wasm/graph_service.{js,wasm}`.

Or use the convenience script (builds WASM and copies to the frontend's public folder):

    ./build_wasm.sh

## Adding a new algorithm

1. Implement it as a templated function in `include/algorithm/<name>.hpp`
2. Add a binding in `src/bindings.cpp`:
   - A `runX(const std::string& request_json)` function that parses input, runs the
     algorithm, and serializes the result
   - An `emscripten::function("runX", &runX);` line in the `EMSCRIPTEN_BINDINGS` block
3. Rebuild and copy artifacts: `./build_wasm.sh`

## API

The WASM module exposes functions taking and returning JSON strings. Currently:

### `runDFS(requestJson: string) -> string`

**Request:**
```json
{
  "directed": true,
  "vertices": ["A", "B", "C"],
  "edges": [
    { "from": "A", "to": "B", "weight": 1 }
  ],
  "startVertex": "A"
}
```

**Response:**
```json
{
  "visitOrder": ["A", "B", ...],
  "vertexTraces": { "A": ["A", "B", ...], ... },
  "edgeTraces": { "A": [{ "from": "A", "to": "B", "weight": 1 }, ...], ... },
  "vertexStepsFromStart": ["A", "B", ...],
  "edgeStepsFromStart": [{ "from": "A", "to": "B", "weight": 1 }, ...]
}
```

## Frontend usage

```typescript
import createGraphServiceModule from '/wasm/graph_service.js';

const Module = await createGraphServiceModule();
const responseJson = Module.runDFS(JSON.stringify(request));
const response = JSON.parse(responseJson);
```