#include <benchmark/benchmark.h>
#include "../hashtabledouble.hpp"
#include <iostream>
#include <random>

static const int arraySize = 10000;

static void HashTableAdd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        HashTableDouble ht(3);
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            ht.insert(i, 0);
        }
        state.PauseTiming();
    }
}
BENCHMARK(HashTableAdd);

static void HashTableRemove(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        HashTableDouble ht(3);
        for(auto i = 0; i < arraySize; i++)
        {
            ht.insert(i, 0);
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            ht.remove(i);
        }
        state.PauseTiming();
    }
}
BENCHMARK(HashTableRemove);

static void HashTableSearch(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        HashTableDouble ht(3);
        for(auto i = 0; i < arraySize; i++)
        {
            ht.insert(i, 0);
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            ht.get(i);
        }
        state.PauseTiming();
    }
}
BENCHMARK(HashTableSearch);

BENCHMARK_MAIN();