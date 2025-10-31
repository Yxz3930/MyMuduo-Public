file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/timer/*.cpp)

add_library(TimerLib STATIC ${SOURCES})

target_include_directories(TimerLib PUBLIC ${CMAKE_SOURCE_DIR}/include)

target_link_libraries(TimerLib PRIVATE LoggerLib)

# 只安装“目标” (库文件)，头文件已由根 CMakeLists.txt 统一安装。
install(TARGETS TimerLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)
