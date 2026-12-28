FROM gcc:13 AS build
WORKDIR /app

RUN apt-get update && apt-get install -y libqqwing-dev && rm -rf /var/lib/apt/lists/*

RUN curl -fsSL https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h -o httplib.h \
 && mkdir -p nlohmann \
 && curl -fsSL https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp -o nlohmann/json.hpp

COPY main.cpp sudoku.cpp sudoku.hpp ./
RUN g++ -O2 -std=c++17 -I. main.cpp sudoku.cpp -o server -lqqwing -static-libstdc++ -static-libgcc

FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y libstdc++6 libqqwing2v5 && rm -rf /var/lib/apt/lists/*
COPY --from=build /app/server /usr/local/bin/server
EXPOSE 8080
CMD ["server"]