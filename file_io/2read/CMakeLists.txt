cmake_minimum_required(VERSION 3.10)

project(2read)

file(GLOB MAIN_SRC ${CMAKE_CURRENT_SOURCE_DIR}/*.c)

add_executable(2read ${MAIN_SRC})

#[[执行命令
 cmake -DCMAKE_TOOLCHAIN_FILE=../imx6ull-toolchain.cmake ..
 make
]]

