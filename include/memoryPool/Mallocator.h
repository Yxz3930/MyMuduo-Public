/**
 * @file Mallocator.h
 * @author yxz (yxz3930@gmail.com)
 * @brief 包装malloc/free形成分配器
 * @version 0.1
 * @date 2025-09-02
 *
 * @copyright Copyright (c) 2025
 *
 */

#ifndef MALLOCATOR_H
#define MALLOCATOR_H

#include <stddef.h>
#include <cstdlib>
#include <new>

template <class T>
class Mallocator
{
public:
    typedef T value_type;

    Mallocator() = default;

    // 拷贝构造
    template <class U>
    constexpr Mallocator(const Mallocator<U> &other) noexcept {}

    /**
     * @brief 分配空间
     *
     * @param n 分配元素的个数
     * @return T*
     */
    T *allocate(size_t n)
    {
        // size_t(-1) 是这个类型的最大值 所有位都是1
        // 如果 n 很大，n * sizeof(T) 可能溢出 size_t，超过数值范围
        if (n > size_t(-1) / sizeof(T))
        {
            throw std::bad_alloc();
        }

        T *ptr = static_cast<T *>(std::malloc(n * sizeof(T)));

        if (ptr)
            return ptr;
        else
            throw std::bad_alloc();
    }

    /**
     * @brief 释放空间
     *
     * @param ptr
     * @param n 类型size_t，这个参数是遵循标准的接口
     * std::allocator 和自定义分配器需要遵循统一的接口规范 void deallocate(T* p, std::size_t n);
     */
    void deallocate(T *ptr, size_t n)
    {
        std::free(ptr);
    }
};

// 这里重载了 相等运算符 == 和 不等运算符 !=。
// 函数返回固定值：
// == 总是 true → 表示 任何两个 Mallocator<T> 都是等价的。
// != 总是 false → 与上面一致

template <class T, class U>
bool operator==(const Mallocator<T> &, const Mallocator<U> &) { return true; }

template <class T, class U>
bool operator!=(const Mallocator<T> &, const Mallocator<U> &) { return false; }

#endif // MALLOCATOR_H