# 创建 CommonLib 静态库
file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/common/*.cpp)
add_library(CommonLib STATIC ${SOURCES})
# 指定 CommonLib 头文件目录
target_include_directories(CommonLib PRIVATE ${CMAKE_SOURCE_DIR}/include) # 对内查找
target_link_libraries(CommonLib PRIVATE LoggerLib)

install(TARGETS CommonLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)