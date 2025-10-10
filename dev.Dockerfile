FROM gcc:15.2-trixie

ENV CXX=/usr/local/bin/g++
ENV C=/usr/local/bin/gcc

# Ideally, keep all installations within 1 RUN statement to reduce the number of layers to the image when building.
RUN apt-get update \
    && apt install -y \
        gdb \
        valgrind \
        libboost-all-dev \
        curl \
        cmake \
        clang \
        clang-format \
        gfortran-
# no need for gfortran
# no trailing "\" or it will break VSCode launching dev container