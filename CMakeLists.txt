cmake_minimum_required(VERSION 3.14)
project(lru_cache)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(lru_test main.cpp)
target_link_libraries(lru_test Threads::Threads)

target_compile_options(lru_test PRIVATE -fsanitize=thread -g)
target_link_options(lru_test PRIVATE -fsanitize=thread)
