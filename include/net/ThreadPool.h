#ifndef THREADPOOL_H
#define THREADPOOL_H

#include <iostream>
#include <thread>
#include <mutex>
#include <functional>
#include <condition_variable>
#include <deque>
#include <vector>
#include <atomic>
#include <future>
#include "logger/Logger.h"

class EventLoop;

struct WorkerContext
{

    std::function<void()> task; // 实际上就只有一个loop 没有其他函数了 所以这里只设置一个回调函数
    /**
     * 既然只有一个方法了 那么应该就不需要设置条件变量和互斥锁了
     */
    std::thread thread;
    EventLoop *loop = nullptr;
};

class ThreadPool
{
private:
    // 设定线程数量和任务队列大小
    std::atomic_int m_threadNums;
    std::atomic_int m_taskMaxNums;

    std::atomic_int m_max_tasks; // 最大的任务数量

    using EventLoopPtrVector = std::vector<EventLoop *>;

    std::vector<WorkerContext> m_workerContext;

public:
    std::atomic_bool m_running{false};

public:
    ThreadPool(int threadNums, int taskMaxNums);

    ~ThreadPool();

    /// @brief 线程池开始创建线程工作
    void start(EventLoopPtrVector &loopVec);

    // 消费者工作函数 执行m_workerContext索引为idx的工作函数
    void worker(int idx, EventLoop *loop);

    /// @brief 停止线程池工作
    void stop();
};

#endif // THREADPOOL_H