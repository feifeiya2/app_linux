cmake_minimum_required(VERSION 3.10)

project(re_port)

add_executable(re_port re_port.c)

target_link_libraries(re_port rt)
#[[执行命令
 cmake -DCMAKE_TOOLCHAIN_FILE=../imx6ull-toolchain.cmake ..
 make
]]

