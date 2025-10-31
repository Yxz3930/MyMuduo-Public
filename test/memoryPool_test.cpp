#include "memoryPool/MemoryPool.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <thread>
#include <numeric>
#include <cassert>
#include <utility>

using namespace memory_pool;
using Clock = std::chrono::steady_clock;

constexpr int loopNums = 100000;
constexpr int repeatTimes = 10;
constexpr int threadCount = 4;
constexpr size_t allocSizes[] = {8, 16, 32, 64, 128, 256, 512};

// 使用内存池分配
void useMemoryPoolTask()
{
    std::vector<std::pair<void *, size_t>> ptrVec;
    ptrVec.reserve(loopNums * std::size(allocSizes));

    for (int i = 0; i < loopNums; ++i)
    {
        for (size_t size : allocSizes)
        {
            void *p = MemoryPool::allocate(size);
            assert(p != nullptr);
            ptrVec.emplace_back(p, size);
        }
    }

    for (auto &[p, s] : ptrVec)
        MemoryPool::deallocate(p, s);
}

// 使用 new/delete 分配
void useNewDeleteTask()
{
    std::vector<std::pair<void *, size_t>> ptrVec;
    ptrVec.reserve(loopNums * std::size(allocSizes));

    for (int i = 0; i < loopNums; ++i)
    {
        for (size_t size : allocSizes)
        {
            void *p = ::operator new(size);
            assert(p != nullptr);
            ptrVec.emplace_back(p, size);
        }
    }

    for (auto &[p, s] : ptrVec)
        ::operator delete(p, s);
}

// 计时函数模板
template <typename Func>
int64_t measure(Func &&f)
{
    auto start = Clock::now();
    f();
    auto end = Clock::now();
    return std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
}

// 平均计算函数
double computeAverage(const std::vector<double> &v)
{
    return std::accumulate(v.begin(), v.end(), 0.0) / v.size();
}

// 主程序
int main()
{
    std::vector<double> speedupSingle;

    std::cout << "\n===== 单线程测试 =====\n";
    // 预热内存池
    useMemoryPoolTask();

    for (int i = 0; i < repeatTimes; ++i)
    {
        auto t_pool = measure(useMemoryPoolTask);
        auto t_new = measure(useNewDeleteTask);
        double ratio = (t_new - t_pool) * 100.0 / t_new;
        speedupSingle.push_back(ratio);
        std::cout << "Round " << i + 1 << ": pool = " << t_pool << "us, new/delete = " << t_new
                  << "us, speedup = " << ratio << "%\n";
    }

    std::cout << "Average speedup (single-thread): " << computeAverage(speedupSingle) << "%\n";

    std::vector<double> speedupMulti;
    std::cout << "\n===== 多线程测试 (" << threadCount << " threads) =====\n";

    for (int i = 0; i < repeatTimes; ++i)
    {
        auto t_pool = measure([&]()
                              {
            std::vector<std::thread> threads;
            for (int j = 0; j < threadCount; ++j)
                threads.emplace_back(useMemoryPoolTask);
            for (auto& t : threads) t.join(); });

        auto t_new = measure([&]()
                             {
            std::vector<std::thread> threads;
            for (int j = 0; j < threadCount; ++j)
                threads.emplace_back(useNewDeleteTask);
            for (auto& t : threads) t.join(); });

        double ratio = (t_new - t_pool) * 100.0 / t_new;
        speedupMulti.push_back(ratio);
        std::cout << "Round " << i + 1 << ": pool = " << t_pool << "us, new/delete = " << t_new
                  << "us, speedup = " << ratio << "%\n";
    }

    std::cout << "Average speedup (multi-thread): " << computeAverage(speedupMulti) << "%\n";
    return 0;
}
