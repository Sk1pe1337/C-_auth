# ── Stage 1: сборка ──────────────────────────────────────────
FROM ubuntu:24.04 AS builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake git \
    libpq-dev libpqxx-dev \
    libasio-dev \
    libcrypt-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY Crow/ ./Crow/
COPY json/ ./json/
COPY CMakeLists.txt .
COPY src/ ./src/
COPY include/ ./include/

RUN cmake -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel $(nproc)

# ── Stage 2: запуск ──────────────────────────────────────────
FROM ubuntu:24.04 AS runtime

RUN apt-get update && apt-get install -y --no-install-recommends \
    libpq5 libpqxx-7.8 libcrypt1 \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /src/build/auth_service /usr/local/bin/auth_service

EXPOSE 8080

ENTRYPOINT ["/usr/local/bin/auth_service"]
