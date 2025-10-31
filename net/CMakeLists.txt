file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/net/*.cpp)

add_library(NetLib STATIC ${SOURCES})


target_include_directories(NetLib PUBLIC ${CMAKE_SOURCE_DIR}/include)

# 如果 NetLib 需要依赖其他库（比如 HttpLib 或 CommonLib）
target_link_libraries(NetLib PRIVATE CommonLib TimerLib LoggerLib MemoryPoolLib)


install(TARGETS NetLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
