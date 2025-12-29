#include <benchmark/benchmark.h>
#include "../forwardlist.hpp"
#include <iostream>
#include <random>

static const int arraySize = 10000;

static void ForwardListAddStart(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        ForwardList fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.addHead("123");
        }
        state.PauseTiming();
    }
}
BENCHMARK(ForwardListAddStart);

static void ForwardListAddEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        ForwardList fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.addTail("123");
        }
        state.PauseTiming();
    }
}
BENCHMARK(ForwardListAddEnd);

static void ForwardListAddRandom(benchmark::State& state)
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
        ForwardList fl;
        state.ResumeTiming();
        for(auto i = 0; i < arraySize; i++)
        {
            fl.insert("123", indexes[i]);
        }
        state.PauseTiming();
    }
}
BENCHMARK(ForwardListAddRandom);

static void ForwardListRemoveStart(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        ForwardList fl;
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
BENCHMARK(ForwardListRemoveStart);

static void ForwardListRemoveEnd(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        ForwardList fl;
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
BENCHMARK(ForwardListRemoveEnd);

static void ForwardListRemoveRandom(benchmark::State& state)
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
        ForwardList fl;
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
BENCHMARK(ForwardListRemoveRandom);

BENCHMARK_MAIN();