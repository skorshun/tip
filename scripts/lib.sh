# shellcheck shell=bash
# Общее для скриптов: подключается через source.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."

# Homebrew не добавляет LLVM в PATH, поэтому делаем это сами.
if [ -d /opt/homebrew/opt/llvm/bin ]; then
    PATH="$PATH:/opt/homebrew/opt/llvm/bin"
fi

need() {
    command -v "$1" >/dev/null || { echo "Не найден $1. Как поставить: docs/quality.md"; exit 1; }
}

cpp_files() {
    git ls-files --cached --others --exclude-standard '*.cpp' '*.h'
}
