#!/usr/bin/env bash
set -euo pipefail
DIR="$(dirname "$0")"
ROOT="$(cd "$DIR/.." && pwd)"
MAKEFILE="$ROOT/Makefile"

echo "[build]" >&2
make -C "$ROOT" etapa5 >/dev/null
BIN="$ROOT/etapa5"

FAIL=0
for src in "$DIR"/*.src; do
  name=$(basename "$src" .src)
  expect="$DIR/$name.expect"
  echo -n "Teste $name: "
  out=$("$BIN" < "$src" || true)
  if [[ ! -s "$expect" ]]; then
    echo "SEM EXPECT"; continue
  fi
  # Compara se o prefixo esperado aparece nas primeiras linhas
  if grep -q "$(head -n1 "$expect")" <<< "$out"; then
    echo "OK"
  else
    echo "FALHOU"; FAIL=1
    echo "--- Saída ---"; echo "$out" | head -n 20
  fi
done

if [[ $FAIL -ne 0 ]]; then
  echo "Alguns testes falharam" >&2
  exit 1
else
  echo "Todos os testes passaram (verificação de prefixo)." >&2
fi
