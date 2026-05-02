# C++ Service Template

Template repository for portfolio microservices written in C++ (with optional pure C algorithm code).

## Stack
- **Drogon** — HTTP framework
- **vcpkg** — dependency manager (manifest mode)
- **CMake** — build system
- **Catch2** — testing
- **Docker** — multi-stage build for slim runtime images

## Structure
- `src/main.cpp` — server entry point
- `src/handlers/` — REST endpoint handlers
- `src/algorithm/` — algorithm logic (pure C or C++)
- `include/` — headers
- `tests/` — unit tests
- `openapi.yaml` — API contract
- `Dockerfile` — multi-stage container build

## Local development

Build:
```bash
cmake -B build -DCMAKE_TOOLCHAIN_FILE=$VCPKG_ROOT/scripts/buildsystems/vcpkg.cmake
cmake --build build --parallel
./build/service
```

Test the health endpoint:
```bash
curl http://localhost:8080/health
```

## Container build
```bash
docker build -t service-name .
docker run -p 8080:8080 service-name
```

## Creating a new service from this template

Click "Use this template" on GitHub. Then update:
1. `vcpkg.json` — name field
2. `CMakeLists.txt` — project name
3. `openapi.yaml` — title, paths, schemas
4. `README.md` — describe what the service does
5. Implement your algorithm in `src/algorithm/` and expose endpoints in `src/handlers/`.
