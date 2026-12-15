FROM ubuntu:noble

# Release the Qt llvm-mingw binaries were built with (see the runtime archive they ship).
ARG LLVM_MINGW_VERSION=20260602

RUN apt update && apt install -y ca-certificates gnupg wget

RUN wget -O - https://apt.kitware.com/keys/kitware-archive-latest.asc 2>/dev/null | \
    gpg --dearmor - | \
    tee /usr/share/keyrings/kitware-archive-keyring.gpg >/dev/null

RUN echo 'deb [signed-by=/usr/share/keyrings/kitware-archive-keyring.gpg] https://apt.kitware.com/ubuntu/ noble main' | \
    tee /etc/apt/sources.list.d/kitware.list >/dev/null

# Host Qt tools (moc, rcc...) are linked against glib
RUN apt update && apt install -y --no-install-recommends libglib2.0-0t64 \
    cmake-data=4.4.5-0kitware1ubuntu24.04.1 cmake=4.4.5-0kitware1ubuntu24.04.1 ninja-build \
    xz-utils git patch python3-jinja2 python3-pip

RUN wget https://github.com/mstorsjo/llvm-mingw/releases/download/${LLVM_MINGW_VERSION}/llvm-mingw-${LLVM_MINGW_VERSION}-ucrt-ubuntu-22.04-x86_64.tar.xz && \
    mkdir /opt/llvm-mingw && \
    tar -C /opt/llvm-mingw --strip-components=1 -xf llvm-mingw-${LLVM_MINGW_VERSION}-ucrt-ubuntu-22.04-x86_64.tar.xz && \
    rm llvm-mingw-${LLVM_MINGW_VERSION}-ucrt-ubuntu-22.04-x86_64.tar.xz

ENV LLVM_MINGW="/opt/llvm-mingw"
ENV PATH="${LLVM_MINGW}/bin:$PATH"

# No prebuilt llvm-mingw release exists. Every solver but CP-SAT is disabled, although the
# library still bundles routing and the other cores. g++ and make build the host protoc.
ARG ORTOOLS_VERSION=v9.15
COPY ortools-mingw.patch static-deps.cmake ./
RUN apt install -y --no-install-recommends g++ make && \
    git clone --depth 1 -b ${ORTOOLS_VERSION} https://github.com/google/or-tools.git /tmp/or-tools && \
    git -C /tmp/or-tools apply /ortools-mingw.patch && \
    cmake -S /tmp/or-tools -B /tmp/or-tools/build -G Ninja \
        -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_SYSTEM_PROCESSOR=x86_64 \
        -DCMAKE_C_COMPILER=x86_64-w64-mingw32-clang -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-clang++ \
        -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
        -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/opt/ortools \
        -DCMAKE_PROJECT_INCLUDE=/static-deps.cmake \
        -DBUILD_DEPS=ON \
        -DBUILD_SAMPLES=OFF -DBUILD_EXAMPLES=OFF -DBUILD_TESTING=OFF \
        -DBUILD_FLATZINC=OFF -DBUILD_MATH_OPT=OFF \
        -DUSE_BOP=OFF -DUSE_GLOP=OFF -DUSE_COINOR=OFF -DUSE_HIGHS=OFF \
        -DUSE_PDLP=OFF -DUSE_SCIP=OFF -DUSE_GUROBI=OFF -DUSE_XPRESS=OFF && \
    cmake --build /tmp/or-tools/build && \
    cmake --install /tmp/or-tools/build && \
    test -z "$(find /opt/ortools -name '*.dll' -o -name '*.dll.a')" && \
    rm -rf /tmp/or-tools

# Releases up to 3.3.0 do not handle the per architecture repository layout of Qt >= 6.12.
RUN pip install --break-system-packages \
    "git+https://github.com/miurahr/aqtinstall.git@4c759852b1108cc801d8e24979136b895b5155d4"

# Declared late, a Qt update would otherwise invalidate the cached or-tools build
ARG QT_VERSION=6.12.0
RUN aqt install-qt -O /opt/qt linux desktop ${QT_VERSION} linux_gcc_64 \
    --archives icu qtbase

RUN aqt install-qt -O /opt/qt windows desktop ${QT_VERSION} win64_llvm_mingw \
    --archives qtbase qtsvg

COPY patches.patch .
# Windows headers are CRLF, which patch refuses to match against an LF patch
RUN sed -i 's/\r$//' "/opt/qt/${QT_VERSION}/llvm-mingw_64/include/QtCore/qtmetamacros.h" && \
    patch -p0 -d "/opt/qt/${QT_VERSION}/gcc_64/include" < patches.patch && \
    patch -p0 -d "/opt/qt/${QT_VERSION}/llvm-mingw_64/include" < patches.patch

# clang crashes generating code for __builtin_operator_new in a module unit whose global module
# fragment never declared the global operator new, which libc++ allocations hit everywhere.
RUN ALLOCATE_H=${LLVM_MINGW}/x86_64-w64-mingw32/include/c++/v1/__new/allocate.h && \
    grep -q '__builtin_operator_new(' $ALLOCATE_H && \
    sed -i 's/__builtin_operator_new(/::operator new(/g; s/__builtin_operator_delete(/::operator delete(/g' $ALLOCATE_H

# GitHub runs container jobs with another HOME, where a global configuration is not read
RUN git config --system --add safe.directory '*'
