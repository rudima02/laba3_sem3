#include <benchmark/benchmark.h>
#include "../array.hpp"
#include <iostream>
#include <random>

static const int arraySize = 10000;

static void ArrayAddStart(benchmark::State& state)
{
    Array arr;
    for (auto _ : state)
    {
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123", 0);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayAddStart);

static void ArrayAddEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        Array arr;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123");
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayAddEnd);

static void ArrayAddRandom(benchmark::State& state)
{
    std::random_device rd; 
    std::mt19937 gen(rd());
    std::vector<int> indexes(10000);
    for(int i = 0; i < arraySize; i++)
    {
        std::uniform_int_distribution<> distrib(0, i); 
        indexes[i] = distrib(gen);
    }
    for (auto _ : state)
    {
        state.PauseTiming();
        Array arr;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123", indexes[i]);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayAddRandom);

static void ArrayRemoveStart(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        Array arr;
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            arr.remove(0);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayRemoveStart);

static void ArrayRemoveEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        Array arr;
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            arr.remove(arr.getSize()-1);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayRemoveEnd);

static void ArrayRemoveRandom(benchmark::State& state)
{
    std::random_device rd; 
    std::mt19937 gen(rd());
    std::vector<int> indexes(10000);
    for(int i = 0; i < arraySize; i++)
    {
        std::uniform_int_distribution<> distrib(0, arraySize-i-1);
        indexes[i] = distrib(gen);
    }
    for (auto _ : state)
    {
        state.PauseTiming();
        Array arr;
        for(auto i = 0; i < arraySize; i++)
        {
            arr.add("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            arr.remove(indexes[i]);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ArrayRemoveRandom);

BENCHMARK_MAIN();