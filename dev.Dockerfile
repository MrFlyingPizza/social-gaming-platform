FROM gcc:15.2-trixie

# Ideally, keep all installations within 1 RUN statement to reduce the number of layers to the image when building.
RUN wget -qO- https://apt.llvm.org/llvm-snapshot.gpg.key | tee /etc/apt/trusted.gpg.d/apt.llvm.org.asc \
    && CLANG_SOURCES=clang.list \
    && CLANG_SOURCES_FILE=/etc/apt/sources.list.d/${CLANG_SOURCES} \
    && echo "deb [trusted=yes] http://apt.llvm.org/trixie/ llvm-toolchain-trixie-21 main" >> $CLANG_SOURCES_FILE \
    && echo "deb-src [trusted=yes] http://apt.llvm.org/trixie/ llvm-toolchain-trixie-21 main" >> $CLANG_SOURCES_FILE \
    && apt-get update -y \
    && apt install -y \
        gdb \
        valgrind \
        libboost-all-dev \
        curl \
        cmake \
        clang-21 \
        clang-format \
        gfortran- \
    && ln -s /usr/bin/clang-21 /usr/local/bin/clang \
    && ln -s /usr/bin/clang++-21 /usr/local/bin/clang++

# no need for gfortran
# no trailing "\" or it will break VSCode launching dev container