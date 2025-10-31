
# 将这个文件夹中的文件制作称库
file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/memoryPool/*.cpp)
add_library(MemoryPoolLib STATIC ${SOURCES})

target_include_directories(MemoryPoolLib PUBLIC ${CMAKE_SOURCE_DIR}/include)



install(TARGETS MemoryPoolLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)