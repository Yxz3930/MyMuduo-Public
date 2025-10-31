# 这个文件夹中的文件进行编译输出 得到可执行文件
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/output)

add_compile_options(-Wall -O2)

add_executable(EchoServer testServer.cpp)
target_link_libraries(EchoServer NetLib CommonLib LoggerLib TimerLib)

add_executable(EchoClient testClient.cpp)
target_link_libraries(EchoClient NetLib CommonLib LoggerLib TimerLib)

add_executable(EchoClientNonLoop testClientNonLoop.cpp)
target_link_libraries(EchoClientNonLoop NetLib CommonLib LoggerLib TimerLib)

add_executable(HttpServer HttpServer.cpp)
target_link_libraries(HttpServer NetLib CommonLib LoggerLib TimerLib HttpLib MemoryPoolLib)
target_compile_options(HttpServer PRIVATE -O2)