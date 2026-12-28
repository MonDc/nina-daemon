FROM gcc:13 AS build
WORKDIR /app

RUN apt-get update && apt-get install -y libqqwing-dev && rm -rf /var/lib/apt/lists/*

# fetch single-header libs
RUN curl -fsSL https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h -o httplib.h \
 && curl -fsSL https://raw.githubusercontent.com/nlohmann/json/develop/single_include/nlohmann/json.hpp -o json.hpp

COPY main.cpp .
RUN g++ -O2 -std=c++17 main.cpp -o server -lqqwing

FROM debian:bookworm-slim
RUN apt-get update && apt-get install -y libstdc++6 libqqwing2v5 && rm -rf /var/lib/apt/lists/*
COPY --from=build /app/server /usr/local/bin/server
EXPOSE 8080
CMD ["server"]