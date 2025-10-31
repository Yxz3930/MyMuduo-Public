file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/logger/*.cpp)
add_library(LoggerLib STATIC ${SOURCES})


target_include_directories(LoggerLib PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(LoggerLib PRIVATE NetLib)

find_package(fmt REQUIRED)
target_link_libraries(LoggerLib PRIVATE TimerLib fmt::fmt)

install(TARGETS LoggerLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

