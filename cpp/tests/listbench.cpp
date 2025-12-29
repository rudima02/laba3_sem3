#include <benchmark/benchmark.h>
#include "../list.hpp"
#include <iostream>
#include <random>

static const int arraySize = 10000;

static void ListAddStart(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        List fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.addHead("123");
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListAddStart);

static void ListAddEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        List fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.addTail("123");
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListAddEnd);

static void ListAddRandom(benchmark::State& state)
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
        List fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.insert("123", indexes[i]);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListAddRandom);

static void ListRemoveStart(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        List fl;
        for(int i = 0; i < arraySize; i++)
        {
            fl.addHead("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.removeHead();
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListRemoveStart);

static void ListRemoveEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        List fl;
        for(int i = 0; i < arraySize; i++)
        {
            fl.addHead("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.removeTail();
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListRemoveEnd);

static void ListRemoveRandom(benchmark::State& state)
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
        List fl;
        for(int i = 0; i < arraySize; i++)
        {
            fl.addHead("123");
        }
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.remove(indexes[i]);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ListRemoveRandom);

BENCHMARK_MAIN();