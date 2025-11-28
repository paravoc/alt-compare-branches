FROM registry.altlinux.org/alt/alt

RUN apt-get update && apt-get install -y \
    gcc-c++ \
    cmake \
    make \
    libcurl-devel \
    jsoncpp-devel \
    git \
    pkgconfig

WORKDIR /app
COPY . .

RUN rm -rf build && mkdir build && cd build && cmake .. && make

CMD ["./build/package-comparator", "p10", "p9", "/app/comparison.json"]
