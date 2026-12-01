#include <benchmark/benchmark.h>

#include "ArrayStructure.hpp"
#include "CompleteBinaryTree.hpp"
#include "DoubleHashingHashTable.hpp"
#include "DoublyLinkedList.hpp"
#include "LinearProbingHashTable.hpp"
#include "QueueStructure.hpp"
#include "SinglyLinkedList.hpp"
#include "StackStructure.hpp"

#include <string>

using namespace std;

// бенчмарк добавления в конец массива
static void BM_ArrayPushBack(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        ArrayStructure arr;
        for (int i = 0; i < count; ++i) {
            arr.pushBack("item");
        }
        benchmark::DoNotOptimize(arr.length());
    }
}
BENCHMARK(BM_ArrayPushBack)->Arg(100)->Arg(1000)->Arg(5000);

// бенчмарк вставки в начало односвязного списка
static void BM_SinglyListPushHead(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        SinglyLinkedList list;
        for (int i = 0; i < count; ++i) {
            list.pushHead("item");
        }
        benchmark::DoNotOptimize(list.length());
    }
}
BENCHMARK(BM_SinglyListPushHead)->Arg(100)->Arg(1000)->Arg(5000);

// бенчмарк добавления в конец двусвязного списка
static void BM_DoublyListPushTail(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        DoublyLinkedList list;
        for (int i = 0; i < count; ++i) {
            list.pushTail("item");
        }
        benchmark::DoNotOptimize(list.length());
    }
}
BENCHMARK(BM_DoublyListPushTail)->Arg(100)->Arg(1000)->Arg(5000);

// бенчмарк работы стека
static void BM_StackPushPop(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        StackStructure st;
        for (int i = 0; i < count; ++i) {
            st.push("val");
        }
        while (!st.empty()) {
            benchmark::DoNotOptimize(st.pop());
        }
    }
}
BENCHMARK(BM_StackPushPop)->Arg(100)->Arg(1000);

// бенчмарк работы очереди
static void BM_QueuePushPop(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        QueueStructure q;
        for (int i = 0; i < count; ++i) {
            q.push("val");
        }
        while (!q.empty()) {
            benchmark::DoNotOptimize(q.pop());
        }
    }
}
BENCHMARK(BM_QueuePushPop)->Arg(100)->Arg(1000);

// бенчмарк вставки и поиска в полном бинарном дереве
static void BM_CompleteTreeInsert(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        CompleteBinaryTree tree;
        for (int i = 0; i < count; ++i) {
            tree.insert("n");
        }
        benchmark::DoNotOptimize(tree.size());
    }
}
BENCHMARK(BM_CompleteTreeInsert)->Arg(100)->Arg(1000);

// бенчмарк линейного пробирования
static void BM_LinearHashInsertFind(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        LinearProbingHashTable ht(static_cast<size_t>(count * 2 + 1));
        for (int i = 0; i < count; ++i) {
            ht.insert(i * 17 + 3, "v");
        }
        for (int i = 0; i < count; ++i) {
            benchmark::DoNotOptimize(ht.find(i * 17 + 3));
        }
    }
}
BENCHMARK(BM_LinearHashInsertFind)->Arg(100)->Arg(1000);

// бенчмарк двойного хеширования
static void BM_DoubleHashInsertFind(benchmark::State& state) {
    int count = static_cast<int>(state.range(0));
    for (auto _ : state) {
        DoubleHashingHashTable ht(static_cast<size_t>(count * 2 + 1));
        for (int i = 0; i < count; ++i) {
            ht.insert(i * 17 + 3, "v");
        }
        for (int i = 0; i < count; ++i) {
            benchmark::DoNotOptimize(ht.find(i * 17 + 3));
        }
    }
}
BENCHMARK(BM_DoubleHashInsertFind)->Arg(100)->Arg(1000);

BENCHMARK_MAIN();
