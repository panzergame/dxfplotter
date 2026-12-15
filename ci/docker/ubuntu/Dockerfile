FROM ubuntu:noble

ARG QT_VERSION=6.12.0

RUN apt update && apt install -y ca-certificates gnupg wget

RUN wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | \
    gpg --dearmor - | \
    tee /usr/share/keyrings/kitware-archive-keyring.gpg >/dev/null

RUN echo 'deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] https://apt.kitware.com/ubuntu/ noble main' | \
    tee /etc/apt/sources.list.d/kitware.list >/dev/null

RUN apt update && apt install -y libglib2.0-bin libdbus-1-3 libgtk-3-0 \
    libxcb* libxkbcommon* \
    freeglut3-dev \
    build-essential cmake-data=4.4.5-0kitware1ubuntu24.04.1 cmake=4.4.5-0kitware1ubuntu24.04.1 ninja-build \
    fuse file

RUN apt install -y software-properties-common && \
    add-apt-repository -y ppa:ubuntu-toolchain-r/test && \
    apt update && apt install -y libstdc++-15-dev

RUN wget -O - https://apt.llvm.org/llvm-snapshot.gpg.key | \
    gpg --dearmor - | \
    tee /usr/share/keyrings/llvm-archive-keyring.gpg >/dev/null

RUN echo 'deb [signed-by=/usr/share/keyrings/llvm-archive-keyring.gpg] https://apt.llvm.org/noble/ llvm-toolchain-noble-20 main' | \
    tee /etc/apt/sources.list.d/llvm.list >/dev/null

# Recommended packages are skipped as they pull the whole LLVM development files
RUN apt update && apt install -y --no-install-recommends clang-20 clang-tools-20 libclang-rt-20-dev llvm-20

RUN apt update && apt install -y git patch python3-jinja2 python3-pip
RUN pip install aqtinstall cpp-coveralls --break-system-packages

RUN aqt install-qt -O /opt/qt linux desktop ${QT_VERSION} \
    --archives icu qtbase qtdeclarative qtsvg qttools \
    --modules qt3d qtshadertools && \
    rm /opt/qt/${QT_VERSION}/gcc_64/lib/libQt6Qml*.a /opt/qt/${QT_VERSION}/gcc_64/lib/libQt6Quick*.a

COPY patches.patch .
RUN patch -p0 -d "/opt/qt/${QT_VERSION}/gcc_64/include" < patches.patch

ENV QTDIR="/opt/qt/${QT_VERSION}/gcc_64"
ENV PATH="${QTDIR}/bin:$PATH"
ENV LD_LIBRARY_PATH="${QTDIR}/lib:/opt/lib"

RUN wget -O - https://github.com/google/or-tools/releases/download/v9.10/or-tools_amd64_ubuntu-24.04_cpp_v9.10.4067.tar.gz | \
    tar -C /opt --strip-components=1 -xz

# GitHub runs container jobs with another HOME, where a global configuration is not read
RUN git config --system --add safe.directory '*'
