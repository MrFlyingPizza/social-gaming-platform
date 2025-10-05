FROM ubuntu:noble

# Ideally, keep all installations within 1 RUN statement to reduce the number of layers to the image when building.
RUN apt-get update && apt-get install -y git build-essential gdb valgrind cmake libboost-all-dev wget curl clang clang-format