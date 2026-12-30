#!/usr/bin/env bash
# Линтеры: clang-tidy (C++) и clazy (Qt). Нужна сборка пресетом debug.
source "$(dirname "$0")/lib.sh"
need clang-tidy
build=build/debug
[ -f $build/compile_commands.json ] || { echo "Сначала: cmake --preset debug"; exit 1; }

# Clang из LLVM не знает, где лежат системные заголовки macOS.
extra=()
if [ "$(uname)" = Darwin ]; then
    extra=(--extra-arg-before="-isysroot$(xcrun --show-sdk-path)")
fi
jobs=$(( $(getconf _NPROCESSORS_ONLN) / 2 ))
sources=$(git ls-files --cached --others --exclude-standard 'src/*.cpp' 'tools/*.cpp')

failed=0

echo "clang-tidy…"
echo "$sources" | xargs -P "$jobs" -n 2 clang-tidy -p $build --quiet ${extra[@]+"${extra[@]}"} \
    || failed=1

if command -v clazy-standalone >/dev/null; then
    echo "clazy…"
    if [ "$(uname)" = Darwin ]; then
        llvm=$(dirname "$(command -v clang-tidy)")
        extra+=(--extra-arg="-resource-dir=$("$llvm/clang" -print-resource-dir)")
    fi
    echo "$sources" | xargs -P "$jobs" -n 2 clazy-standalone -p $build \
        --checks=level1 --header-filter='.*/tip/src/.*' --extra-arg=-Werror ${extra[@]+"${extra[@]}"} \
        || failed=1
fi
exit $failed
