cmake_minimum_required(VERSION 3.25)

project(
    DistributedTradingInfrastructure
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    -Wall
    -Wextra
    -Wpedantic
)

# Dependencies
find_package(Threads REQUIRED)
find_package(cppzmq REQUIRED)

# Market Data Publisher
add_executable(
    market_data_publisher
    apps/market_data_publisher.cpp
)

target_link_libraries(
    market_data_publisher
    PRIVATE
        Threads::Threads
        cppzmq
)

# Strategy Engine
add_executable(
    strategy_engine
    apps/strategy_engine.cpp
)

target_link_libraries(
    strategy_engine
    PRIVATE
        Threads::Threads
        cppzmq
)
