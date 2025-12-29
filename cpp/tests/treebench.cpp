#include <benchmark/benchmark.h>
#include "../fbtree.hpp"
#include <iostream>
#include <random>
#include <algorithm>

static const int arraySize = 10000;

static void FbTreeAddOrder(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        state.ResumeTiming();
        
        for(auto i = 0; i < arraySize; i++)
        {
            t.add(i);
        }
        
        state.PauseTiming();
        if (!t.isFull()) {
            std::cerr << "Warning: Tree is not full after ordered insertion!" << std::endl;
        }
    }
}
BENCHMARK(FbTreeAddOrder);

static void FbTreeAddRandom(benchmark::State& state)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<int> indexes(arraySize);
    
    for(int i = 0; i < arraySize; i++)
    {
        indexes[i] = i;
    }
    std::shuffle(indexes.begin(), indexes.end(), gen);
    
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        state.ResumeTiming();
        
        for(auto i = 0; i < arraySize; i++)
        {
            t.add(indexes[i]);
        }
        
        state.PauseTiming();
        if (!t.isFull()) {
            std::cerr << "Warning: Tree is not full after random insertion!" << std::endl;
        }
    }
}
BENCHMARK(FbTreeAddRandom);

static void FbTreeSearchRandom(benchmark::State& state)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<int> indexes(arraySize);
    
    for(int i = 0; i < arraySize; i++)
    {
        indexes[i] = i;
    }
    std::shuffle(indexes.begin(), indexes.end(), gen);
    
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        
        for(int i = 0; i < arraySize; i++)
        {
            t.add(i);
        }
        
        if (!t.isFull()) {
            std::cerr << "Warning: Tree is not full before search benchmark!" << std::endl;
        }
        
        state.ResumeTiming();
        
        for(auto i = 0; i < arraySize; i++)
        {
            auto result = t.search(indexes[i]);
            benchmark::DoNotOptimize(result);
        }
        
        state.PauseTiming();
    }
}
BENCHMARK(FbTreeSearchRandom);

static void FbTreeRemoveRandom(benchmark::State& state)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<int> indexes(arraySize);
    
    for(int i = 0; i < arraySize; i++)
    {
        indexes[i] = i;
    }
    std::shuffle(indexes.begin(), indexes.end(), gen);
    
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        
        for(int i = 0; i < arraySize; i++)
        {
            t.add(i);
        }
        
        if (!t.isFull()) {
            std::cerr << "Warning: Tree is not full before remove benchmark!" << std::endl;
        }
        
        state.ResumeTiming();
        
        for(auto i = 0; i < arraySize; i++)
        {
            t.remove(indexes[i]);
        }
        
        state.PauseTiming();
        
        if (t.root != nullptr) {
            std::cerr << "Warning: Tree is not empty after removing all elements!" << std::endl;
        }
    }
}
BENCHMARK(FbTreeRemoveRandom);

static void FbTreeSearchNotFound(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        
        for(int i = 0; i < arraySize; i += 2)
        {
            t.add(i);
        }
        
        if (!t.isFull()) {
            std::cerr << "Warning: Tree is not full before not-found search benchmark!" << std::endl;
        }
        
        state.ResumeTiming();
        
        for(int i = 1; i < arraySize; i += 2)
        {
            auto result = t.search(i);
            benchmark::DoNotOptimize(result);
        }
        
        state.PauseTiming();
    }
}
BENCHMARK(FbTreeSearchNotFound);

static void FbTreeMixedOperations(benchmark::State& state)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> opDist(0, 2); // 0: add, 1: remove, 2: search
    std::uniform_int_distribution<> valDist(0, arraySize - 1);
    
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        state.ResumeTiming();
        
        for(int i = 0; i < arraySize; i++)
        {
            int operation = opDist(gen);
            int value = valDist(gen);
            
            switch(operation)
            {
                case 0: 
                    t.add(value);
                    break;
                case 1: 
                    t.remove(value);
                    break;
                case 2: 
                    benchmark::DoNotOptimize(t.search(value));
                    break;
            }
        }
        
        state.PauseTiming();
    }
}
BENCHMARK(FbTreeMixedOperations);

static void FbTreeIsFullCheck(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        
        for(int i = 0; i < arraySize; i++)
        {
            t.add(i);
        }
        
        state.ResumeTiming();
        
        for(int i = 0; i < 1000; i++)
        {
            bool full = t.isFull();
            benchmark::DoNotOptimize(full);
        }
        
        state.PauseTiming();
    }
}
BENCHMARK(FbTreeIsFullCheck);

static void FbTreeTraversals(benchmark::State& state)
{
    for (auto _ : state)
    {
        state.PauseTiming();
        FbTree t;
        
        for(int i = 0; i < arraySize; i++)
        {
            t.add(i);
        }
        
        state.ResumeTiming();
        
        std::string result;
        
        t.BFS(result);
        benchmark::DoNotOptimize(result);
        result.clear();
        
        t.DFSin(result);
        benchmark::DoNotOptimize(result);
        result.clear();
        
        t.DFSpre(result);
        benchmark::DoNotOptimize(result);
        result.clear();
        
        t.DFSpost(result);
        benchmark::DoNotOptimize(result);
        
        state.PauseTiming();
    }
}
BENCHMARK(FbTreeTraversals);

BENCHMARK_MAIN();