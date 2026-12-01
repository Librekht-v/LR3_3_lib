cmake_minimum_required(VERSION 3.16)
project(lab3_oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")

set(STRUCT_SOURCES
    src/SerializationUtils.cpp
    src/ArrayStructure.cpp
    src/SinglyLinkedList.cpp
    src/DoublyLinkedList.cpp
    src/StackStructure.cpp
    src/QueueStructure.cpp
    src/CompleteBinaryTree.cpp
    src/LinearProbingHashTable.cpp
    src/DoubleHashingHashTable.cpp
)

add_library(structures STATIC ${STRUCT_SOURCES})
target_include_directories(structures PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(lab3 src/main.cpp)
target_link_libraries(lab3 PRIVATE structures)

find_package(GTest QUIET)
if(GTest_FOUND)
    add_executable(lab3_gtest tests/test_gtest.cpp)
    target_link_libraries(lab3_gtest PRIVATE structures GTest::gtest GTest::gtest_main)
endif()

find_package(Catch2 3 QUIET)
if(Catch2_FOUND)
    add_executable(lab3_catch tests/test_catch.cpp)
    target_link_libraries(lab3_catch PRIVATE structures Catch2::Catch2WithMain)
endif()

find_package(Boost QUIET)
if(Boost_FOUND)
    add_executable(lab3_boost tests/test_boost.cpp)
    target_link_libraries(lab3_boost PRIVATE structures Boost::headers)
endif()

find_package(benchmark QUIET)
if(benchmark_FOUND)
    add_executable(lab3_bench bench/bench.cpp)
    target_link_libraries(lab3_bench PRIVATE structures benchmark::benchmark benchmark::benchmark_main)
    target_compile_options(lab3_bench PRIVATE -O2)
endif()
