# Build stage: compile with full toolchain
FROM ubuntu:24.04 AS builder
RUN apt-get update && apt-get install -y \
    build-essential cmake git curl zip unzip pkg-config \
    && rm -rf /var/lib/apt/lists/*

RUN git clone https://github.com/microsoft/vcpkg /opt/vcpkg \
    && /opt/vcpkg/bootstrap-vcpkg.sh

WORKDIR /app
COPY vcpkg.json ./
COPY CMakeLists.txt ./
COPY src/ ./src/
COPY include/ ./include/

RUN cmake -B build \
    -DCMAKE_TOOLCHAIN_FILE=/opt/vcpkg/scripts/buildsystems/vcpkg.cmake \
    -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

# Runtime stage: minimal image with just the binary
FROM ubuntu:24.04
RUN apt-get update && apt-get install -y \
    libssl3 zlib1g \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /app/build/service /usr/local/bin/service
EXPOSE 8080
CMD ["/usr/local/bin/service"]
