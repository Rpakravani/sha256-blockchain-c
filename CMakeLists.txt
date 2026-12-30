cmake_minimum_required(VERSION 3.10)
project(sha256_blockchain C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

add_executable(blockchain src/demo.c src/blockchain.c)
target_include_directories(blockchain PRIVATE include)
target_link_libraries(blockchain PRIVATE OpenSSL::Crypto)
