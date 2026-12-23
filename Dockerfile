# ==========================================
# Stage 1: Frontend Builder
# ==========================================

FROM node:22-bookworm-slim AS frontend-builder

WORKDIR /app/frontend

COPY frontend/package.json frontend/package-lock.json ./

RUN npm ci

COPY frontend/ ./

RUN npm run build



# ==========================================
# Stage 2: Backend Builder
# ==========================================

FROM debian:trixie-slim AS backend-builder

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    make \
    cmake \
    git \
    ca-certificates \
    libasio-dev \
    nlohmann-json3-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app/backend

COPY backend/ ./

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

RUN cmake --build build --target devshell_server --parallel 2



# ==========================================
# Stage 3: Runtime Image
# ==========================================

FROM debian:trixie-slim AS runtime

RUN apt-get update && apt-get install -y --no-install-recommends \
    nginx \
    libstdc++6 \
    libgcc-s1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app/backend

COPY --from=frontend-builder /app/frontend/dist/ /usr/share/nginx/html/

COPY --from=backend-builder /app/backend/build/devshell_server ./

COPY data/ /app/data/

COPY nginx/nginx.conf /etc/nginx/sites-available/default

COPY entrypoint.sh /app/entrypoint.sh

RUN chmod +x /app/entrypoint.sh

EXPOSE 80

ENTRYPOINT ["/app/entrypoint.sh"]