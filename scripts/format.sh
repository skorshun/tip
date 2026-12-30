#!/usr/bin/env bash
# Форматирует код. С ключом --check только проверяет.
source "$(dirname "$0")/lib.sh"
need clang-format

if [ "${1:-}" = "--check" ]; then
    cpp_files | xargs clang-format --dry-run -Werror
else
    cpp_files | xargs clang-format -i
fi
