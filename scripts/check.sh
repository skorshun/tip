#!/usr/bin/env bash
# Все проверки одной командой. Запускать перед push.
source "$(dirname "$0")/lib.sh"

logs=$(mktemp -d)
trap 'rm -r "$logs"' EXIT

for preset in debug release; do
    [ -f build/$preset/CMakeCache.txt ] || cmake --preset $preset >/dev/null
    echo "Сборка ${preset}…"
    # Без свежей сборки дальше идти нельзя: тесты проверили бы старую программу.
    if ! cmake --build --preset $preset > "$logs/build" 2>&1 || grep -q 'warning:' "$logs/build"; then
        cat "$logs/build"
        echo "✗ сборка ${preset}"
        exit 1
    fi
done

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
exit $failed
