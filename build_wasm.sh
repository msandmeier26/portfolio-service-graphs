#!/bin/bash
set -e

# Build WASM
cmake --build build-wasm

# Copy to frontend
FRONTEND_PATH="$HOME/Portfolio/portfolio-hub/apps/web/public/wasm"
mkdir -p "$FRONTEND_PATH"
cp build-wasm/graph_service.js "$FRONTEND_PATH/"
cp build-wasm/graph_service.wasm "$FRONTEND_PATH/"
echo "WASM artifacts copied to $FRONTEND_PATH"
