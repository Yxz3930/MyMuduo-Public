#include <stddef.h>
#include "MemoryPool.h"
using namespace memory_pool;

/**
 * @brief 仿制 new T
 * example: T* tptr = mynew<T>();
 *
 * @tparam T
 * @tparam Args
 * @param args
 * @return T*
 */
template <typename T, typename... Args>
T *mynew(Args &&...args)
{
    int size = sizeof(T);
    void *raw = MemoryPool::allocate(size);
    std::cout << "[mynew] xxx" << std::endl;

    return new (raw) T(std::forward<Args>(args)...);
}

/**
 * @brief 仿制 new T[N]
 * example: T* tarr = mynewArray<T>(N);
 *
 * @tparam T
 * @tparam Args
 * @param n
 * @param args
 * @return T*
 */
template <typename T, typename... Args>
T *mynewArray(int n, Args &&...args)
{
    int size = sizeof(T);
    void *raw = MemoryPool::allocate(size * n);
    T *rawT = static_cast<T *>(raw);

    for (size_t i = 0; i < n; ++i)
        new (rawT + i) T(std::forward<Args>(args)...);

    std::cout << "[mynewArray] xxx" << std::endl;

    return rawT;
}

template <typename T>
void mydelete(T *ptr)
{
    if (!ptr)
        return;

    // 析构
    ptr->~T();

    MemoryPool::deallocate((void *)ptr, sizeof(T));
    std::cout << "[mydelete] xxx" << std::endl;
}

template <typename T>
void mydeleteArray(T *ptr, int n)
{
    if (!ptr)
        return;

    // 析构
    for (int i = 0; i < n; ++i)
        ptr[i].~T();

    MemoryPool::deallocate((void *)ptr, sizeof(T) * n);
    std::cout << "[mydeleteArray] xxx" << std::endl;
}
