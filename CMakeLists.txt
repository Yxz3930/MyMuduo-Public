cmake_minimum_required(VERSION 3.10)

# 设置库和可执行文件在 build 树中的输出路径 在project之前
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 在 CMakeLists.txt 中启用 compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(MyMuduo)

# 设置编译类型为 Debug
# set(CMAKE_BUILD_TYPE Debug)
set(CMAKE_BUILD_TYPE Release)


# 【头文件】: 这一行命令，一次性安装所有头文件！
# 它会将 include/ 目录下的所有内容 (common/, timer/ ...)
# 完整地复制到 <prefix>/include 目录下。
install(DIRECTORY ${CMAKE_SOURCE_DIR}/include/
    DESTINATION include
)

# 添加下一级的文件夹 注意是文件夹名称
add_subdirectory(common)
add_subdirectory(logger)
add_subdirectory(timer)
add_subdirectory(memoryPool)
add_subdirectory(http)
add_subdirectory(net)

# 示例
add_subdirectory(examples)

# 测试案例
add_subdirectory(test)
