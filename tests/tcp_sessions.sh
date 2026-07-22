#!/bin/sh

set -eu

server="$1"
client="$2"
port=43124
server_output=$(mktemp)
first_client_output=$(mktemp)
second_client_output=$(mktemp)
server_pid=""

cleanup() {
    if [ -n "$server_pid" ]; then
        kill "$server_pid" 2>/dev/null || true
        wait "$server_pid" 2>/dev/null || true
    fi
    rm -f "$server_output" "$first_client_output" "$second_client_output"
}
trap cleanup EXIT INT TERM

"$server" "$port" 2 >"$server_output" 2>&1 &
server_pid=$!

# O processo precisa de um pequeno intervalo para entrar em listen(). O loop
# torna o teste estável sem adicionar uma espera fixa desnecessariamente longa.
attempt=0
while ! "$client" "$port" >"$first_client_output" 2>&1; do
    attempt=$((attempt + 1))
    if [ "$attempt" -ge 20 ]; then
        echo "O servidor não ficou disponível a tempo." >&2
        exit 1
    fi
    sleep 0.05
done

"$client" "$port" >"$second_client_output" 2>&1
wait "$server_pid"
server_pid=""

grep -q "Mensagem recebida: Olá do SocketLab! Sessão #1" "$first_client_output"
grep -q "Mensagem recebida: Olá do SocketLab! Sessão #2" "$second_client_output"
grep -q "2 sessão(ões) atendida(s)" "$server_output"
