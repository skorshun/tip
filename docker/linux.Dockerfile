# Среда для проверки TIP под Linux. Повторяет CI: та же Ubuntu и тот же Qt.
# Самой программы внутри нет, код подключает scripts/check-linux.sh.
FROM ubuntu:24.04

RUN apt-get update -qq \
    && DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends \
        ca-certificates git rsync python3-venv \
        cmake ninja-build g++ clang clang-tidy libclang-rt-18-dev \
        libgl1-mesa-dev libxkbcommon-dev libfontconfig1 libdbus-1-3 libglib2.0-0 libegl1 \
    && rm -rf /var/lib/apt/lists/*

# Версии менять вместе с .github/workflows/build.yml.
ARG QT_VERSION=6.12.1
ARG AQT_COMMIT=4c759852b1108cc801d8e24979136b895b5155d4

# На Mac с Apple Silicon контейнер работает на ARM, на обычном компьютере на x86.
RUN python3 -m venv /opt/aqt \
    && /opt/aqt/bin/pip install -q "git+https://github.com/miurahr/aqtinstall.git@${AQT_COMMIT}" \
    && if [ "$(uname -m)" = aarch64 ]; then host=linux_arm64 arch=linux_gcc_arm64; \
       else host=linux arch=linux_gcc_64; fi \
    && /opt/aqt/bin/aqt install-qt "$host" desktop "$QT_VERSION" "$arch" -O /opt/qt \
    && ln -s /opt/qt/"$QT_VERSION"/* /opt/qt/current \
    && rm -rf /opt/aqt

ENV CMAKE_PREFIX_PATH=/opt/qt/current \
    LD_LIBRARY_PATH=/opt/qt/current/lib

# Код принадлежит пользователю компьютера, а не контейнера, и git по умолчанию этого боится.
RUN git config --system --add safe.directory '*'

COPY check.sh /usr/local/bin/tip-check
CMD ["tip-check"]
