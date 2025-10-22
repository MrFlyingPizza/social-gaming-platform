FROM gcc:15.2-trixie

ENV DEBIAN_FRONTEND=noninteractive

RUN wget -qO- https://apt.llvm.org/llvm-snapshot.gpg.key | tee /etc/apt/trusted.gpg.d/apt.llvm.org.asc \
    && CLANG_SOURCES_FILE=/etc/apt/sources.list.d/clang.list \
    && echo "deb [trusted=yes] http://apt.llvm.org/trixie/ llvm-toolchain-trixie-21 main" >> $CLANG_SOURCES_FILE \
    && echo "deb-src [trusted=yes] http://apt.llvm.org/trixie/ llvm-toolchain-trixie-21 main" >> $CLANG_SOURCES_FILE \
    && apt-get update -y \
    && apt-get install -y --no-install-recommends \
        ca-certificates \
        curl \
        git \
        zsh \
        gdb \
        valgrind \
        libboost-all-dev \
        cmake \
        clang-21 \
        clang-format \
        nano \
        vim \
    && ln -sf /usr/bin/clang-21 /usr/local/bin/clang \
    && ln -sf /usr/bin/clang++-21 /usr/local/bin/clang++ \
    && curl -fsSL https://raw.githubusercontent.com/ohmyzsh/ohmyzsh/master/tools/install.sh -o /tmp/ohmyzsh-install.sh \
    && RUNZSH=no CHSH=no KEEP_ZSHRC=yes sh /tmp/ohmyzsh-install.sh --unattended \
    && rm -f /tmp/ohmyzsh-install.sh \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

# Help tools respect zsh
ENV SHELL=/bin/zsh
