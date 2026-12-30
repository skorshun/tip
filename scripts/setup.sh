#!/usr/bin/env bash
# Готовит проект к работе на Mac одной командой. Можно запускать повторно.
source "$(dirname "$0")/lib.sh"

if [ "$(uname)" != Darwin ]; then
    echo "Скрипт рассчитан на macOS. Для других систем: docs/infrastructure.md"
    exit 1
fi
xcode-select -p >/dev/null 2>&1 || { echo "Сначала: xcode-select --install"; exit 1; }
command -v brew >/dev/null || { echo "Сначала поставь Homebrew: https://brew.sh"; exit 1; }

echo "1/3 Зависимости…"
# --no-upgrade: не обновляем то, что уже стоит и может быть нужно другим проектам.
brew bundle install --no-upgrade --file=Brewfile

echo "2/3 Проверки при коммите…"
git config core.hooksPath .githooks

echo "3/3 Сборка и тесты…"
cmake --preset debug >/dev/null
cmake --build --preset debug
ctest --preset debug

echo
echo "Готово. Запуск: open build/debug/src/tip.app"
