#!/bin/bash

set -e

shutdown(){
    echo "Stopping DevShell services..."

    kill -TERM "$BACKEND_PID" 2>/dev/null || true
    kill -QUIT "$NGINX_PID" 2>/dev/null || true

    wait "$BACKEND_PID" 2>/dev/null || true
    wait "$NGINX_PID" 2>/dev/null || true
}

nginx -t

echo "Starting Crow backend..."
./devshell_server &
BACKEND_PID=$!

echo "Starting Nginx..."
nginx -g "daemon off;" &
NGINX_PID=$!

trap 'shutdown; exit 0' SIGTERM SIGINT

echo "DevShell services started."

EXIT_CODE=0

wait -n "$BACKEND_PID" "$NGINX_PID" || EXIT_CODE=$?

shutdown

exit "$EXIT_CODE"