file(GLOB SOURCES ${CMAKE_SOURCE_DIR}/src/http/*.cpp)
add_library(HttpLib STATIC ${SOURCES})


target_include_directories(HttpLib PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(HttpLib PRIVATE NetLib)

install(TARGETS HttpLib
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

