#!/usr/bin/env bash
# Проверяет TIP под Linux в Docker. Первый запуск долгий: скачивается Qt.
source "$(dirname "$0")/lib.sh"
need docker
docker info >/dev/null 2>&1 || { echo "Docker не запущен. Открой Docker Desktop."; exit 1; }

echo "Подготовка образа…"
docker build --quiet --tag tip-linux --file docker/linux.Dockerfile docker >/dev/null

# Том tip-linux-build хранит сборку, поэтому следующие запуски быстрые.
docker run --rm \
    --volume "$PWD":/repo:ro \
    --volume tip-linux-build:/work \
    tip-linux
