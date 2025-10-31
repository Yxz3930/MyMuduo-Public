
/**
 * @file GlobalOverride.h
 * @author yxz (yxz3930@gmail.com)
 * @brief 重载 operator new/delete，分配空间时在前面多分配一点空间用于记录空间大小
 * 这里就完成了内存池与new/delete的对接
 * @version 0.1
 * @date 2025-09-02
 *
 * @copyright Copyright (c) 2025
 *
 */

#ifndef GLOBALOVERRIDE_H
#define GLOBALOVERRIDE_H

#include <stddef.h>
#include "MemoryPool.h"
using namespace memory_pool;

// 分配的额外空间 记录分配空间的大小
constexpr size_t HEAD_SIZE = sizeof(size_t);

/**
 * @brief 重载operator new
 *
 * @param size 需要分配的空间大小
 * @return void*
 */
void *operator new(size_t size)
{
    if (size == 0)
        size = 1;

    // 前面 HEAD_SIZE 大小的空间用于存储实际对象分配的空间大小
    void *raw = MemoryPool::allocate(size + HEAD_SIZE);
    if (!raw)
        throw std::bad_alloc();

    // 往HEAD_SIZE大小的空间中写入实际分配的大小
    *(static_cast<size_t *>(raw)) = size;

    // std::cout << "[operator new] allocate " << size << " bytes" << std::endl;
    // 返回的指针则是没有包含HEAD_SIZE空间的后面的空间
    return static_cast<void *>(HEAD_SIZE + static_cast<char *>(raw));
}

/**
 * @brief 重载operator new[]
 * operator new[] 方法当中参数是需要分配空间的全部大小，这个大小是编译器计算出来的，得到void*指针之后
 * 在placement new当中对每个元素进行初始化构造
 * @param size 这个size是分配的空间的全部大小
 * @return void*
 */
void *operator new[](size_t size)
{
    // std::cout << "[operator new[]] allocate " << size << " bytes" << std::endl;

    return ::operator new(size);
}

void operator delete(void *ptr) noexcept
{
    if (!ptr)
        return;

    // 寻找前面HEAD_SIZE大小的空间 读取分配的空间大小
    void *raw = static_cast<void *>(static_cast<char *>(ptr) - HEAD_SIZE);
    size_t size = *(static_cast<size_t *>(raw));

    MemoryPool::deallocate(raw, size + HEAD_SIZE);

    // std::cout << "[operator delete] deallocate " << size << "bytes" << std::endl;
}

void operator delete[](void *ptr) noexcept
{
    // std::cout << "[operator delete[]] deallocate" << std::endl;

    ::operator delete(ptr);
}

// 可选
void operator delete(void *ptr, size_t size) noexcept
{
    if (!ptr)
        return;

    // 寻找前面HEAD_SIZE大小的空间 读取分配的空间大小
    void *raw = static_cast<void *>(static_cast<char *>(ptr) - HEAD_SIZE);
    MemoryPool::deallocate(raw, size + HEAD_SIZE);

    // std::cout << "[operator delete with size] deallocate" << std::endl;
}

// 可选
void operator delete[](void *ptr, size_t size) noexcept
{

    ::operator delete(ptr, size);
    // std::cout << "[operator delete[] with size] deallocate" << std::endl;
}

#endif // GLOBALOVERRIDE_H