cmake_minimum_required(VERSION 4.1)
project(exchange)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

include_directories(include)

add_executable(exchange apps/main.cpp
        include/orderbook.h
        include/types.h
        src/orderbook.cpp
)

add_subdirectory(test)
