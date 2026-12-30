#!/usr/bin/env bash
# Все проверки одной командой. Запускать перед push.
source "$(dirname "$0")/lib.sh"

for preset in debug release; do
    [ -f build/$preset/CMakeCache.txt ] || cmake --preset $preset >/dev/null
    echo "Сборка ${preset}…"
    cmake --build --preset $preset | grep -E 'warning|error|FAILED' && exit 1
done

logs=$(mktemp -d)
names=()
pids=()
run() { # run <название> <команда...>
    local name=$1
    shift
    "$@" > "$logs/${#names[@]}" 2>&1 &
    names+=("$name")
    pids+=($!)
}

# Проверки не зависят друг от друга, поэтому идут одновременно.
run "формат"         scripts/format.sh --check
run "линтер"         scripts/lint.sh
run "тесты и память" ctest --preset debug
run "секреты"        gitleaks git --no-banner --redact
if [ "$(uname)" = Darwin ]; then
    run "утечки"     scripts/leaks.sh
fi
if command -v actionlint >/dev/null; then
    run "CI-файлы"   actionlint
fi

failed=0
for i in "${!pids[@]}"; do
    if wait "${pids[$i]}"; then
        echo "✓ ${names[$i]}"
    else
        failed=1
        echo "✗ ${names[$i]}"
        cat "$logs/$i"
    fi
done
rm -r "$logs"
exit $failed
