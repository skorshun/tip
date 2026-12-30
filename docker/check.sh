#!/usr/bin/env bash
# Выполняется внутри контейнера: те же шаги, что в CI на Linux.
# /repo — код с компьютера (только чтение), /work — рабочая копия и сборка.
set -euo pipefail

mkdir -p /work/tip
# Сравниваем содержимое, а не время файлов: иначе сборка может не заметить изменений.
rsync -rlp --checksum --delete --exclude=/build --exclude=/.idea /repo/ /work/tip/
cd /work/tip

release() {
    CC=gcc CXX=g++ cmake --preset release -DTIP_WERROR=ON
    cmake --build --preset release
    ctest --preset release
}

quality() {
    CC=clang CXX=clang++ cmake --preset debug -DTIP_WERROR=ON
    cmake --build --preset debug
    ctest --preset debug
    scripts/lint.sh
}

# Части не зависят друг от друга, поэтому идут одновременно.
(set -e; release) > /tmp/release.log 2>&1 &
release_pid=$!
(set -e; quality) > /tmp/quality.log 2>&1 &
quality_pid=$!

failed=0
report() { # report <название> <pid> <лог>
    if wait "$2"; then
        echo "✓ $1"
    else
        failed=1
        echo "✗ $1"
        cat "$3"
    fi
}
report "Linux: сборка GCC и тесты" "$release_pid" /tmp/release.log
report "Linux: линтер, память и утечки" "$quality_pid" /tmp/quality.log
exit $failed
