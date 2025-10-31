# 这个文件夹中的文件进行编译输出 得到可执行文件
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/output)
add_compile_options(-Wall -O2)
add_executable(memoryPool_test memoryPool_test.cpp)
target_link_libraries(memoryPool_test PRIVATE MemoryPoolLib)