#!/bin/bash
set -e

root="$(cd "$(dirname "$0")" && pwd)"
cd "$root"

rm -rf build_gtest build_boost build_catch build_app

# сборка основной программы и бенчмарка
mkdir -p build_app
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build_app/lab3
g++ -std=c++17 -O2 -Iinclude -I/opt/homebrew/opt/google-benchmark/include \
    src/SerializationUtils.cpp src/ArrayStructure.cpp src/SinglyLinkedList.cpp \
    src/DoublyLinkedList.cpp src/StackStructure.cpp src/QueueStructure.cpp \
    src/CompleteBinaryTree.cpp src/LinearProbingHashTable.cpp src/DoubleHashingHashTable.cpp \
    bench/bench.cpp -L/opt/homebrew/opt/google-benchmark/lib -lbenchmark -lbenchmark_main -pthread \
    -o build_app/lab3_bench

sources=(
    ../src/SerializationUtils.cpp
    ../src/ArrayStructure.cpp
    ../src/SinglyLinkedList.cpp
    ../src/DoublyLinkedList.cpp
    ../src/StackStructure.cpp
    ../src/QueueStructure.cpp
    ../src/CompleteBinaryTree.cpp
    ../src/LinearProbingHashTable.cpp
    ../src/DoubleHashingHashTable.cpp
)

echo "=== GoogleTest ==="
mkdir -p build_gtest
cd build_gtest
g++ -std=c++17 -O0 --coverage -I../include -I/opt/homebrew/opt/googletest/include \
    "${sources[@]}" ../tests/test_gtest.cpp \
    -L/opt/homebrew/opt/googletest/lib -lgtest -lgtest_main -pthread -o lab3_gtest
./lab3_gtest
gcovr --html-details coverage_gtest.html --root .. --filter '../src/.*' --filter '../include/.*' --print-summary
cd ..

echo "=== Boost.Test ==="
mkdir -p build_boost
cd build_boost
g++ -std=c++17 -O0 --coverage -I../include -I/opt/homebrew/opt/boost/include \
    "${sources[@]}" ../tests/test_boost.cpp -o lab3_boost
./lab3_boost
gcovr --html-details coverage_boost.html --root .. --filter '../src/.*' --filter '../include/.*' --print-summary
cd ..

echo "=== Catch2 ==="
mkdir -p build_catch
cd build_catch
g++ -std=c++17 -O0 --coverage -I../include -I/opt/homebrew/opt/catch2/include \
    "${sources[@]}" ../tests/test_catch.cpp \
    -L/opt/homebrew/opt/catch2/lib -lCatch2Main -lCatch2 -o lab3_catch
./lab3_catch
gcovr --html-details coverage_catch.html --root .. --filter '../src/.*' --filter '../include/.*' --print-summary
cd ..
