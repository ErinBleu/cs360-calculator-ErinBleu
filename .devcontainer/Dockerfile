FROM ubuntu:20.04

RUN apt-get update && apt-get install -y \
    build-essential \
    gdb \
    clang \
    lldb \
    valgrind \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /workspace

CMD ["bash"]