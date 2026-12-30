cmake_minimum_required(VERSION 3.10)
project(A12 C)

set(CMAKE_C_COMPILER clang)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDRAD_REQUIRED ON)

include_directories(include)

add_executable(blockchain src/main.c src/blockchain.c)

target_link_libraries(blockchain crypto)

target_link_libraries(blockchain ${CMAKE_SOURCE_DIR}/lib/libcheck-amd64.so)
