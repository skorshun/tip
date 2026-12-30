#!/usr/bin/env bash
# Ищет утечки памяти: запускает тесты под системной утилитой leaks (только macOS).
# На Linux то же самое делает AddressSanitizer в пресете debug.
source "$(dirname "$0")/lib.sh"
need leaks

# leaks не работает вместе с AddressSanitizer, поэтому берём сборку release.
export QT_QPA_PLATFORM=offscreen
pids=()
for test in build/release/tests/tst_*; do
    [ -x "$test" ] && [ -f "$test" ] || continue
    (
        if leaks --quiet --atExit -- "$test" > "$test.leaks.log" 2>&1; then
            echo "ок       $(basename "$test")"
        else
            echo "УТЕЧКА   $(basename "$test"), подробности: $test.leaks.log"
            exit 1
        fi
    ) &
    pids+=($!)
done
failed=0
for pid in "${pids[@]}"; do wait "$pid" || failed=1; done
exit $failed
