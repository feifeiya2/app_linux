cmake_minimum_required(VERSION 3.10)

project(2block)

file(GLOB MAIN_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/inc)

add_executable(2block ${MAIN_SRC})

#[[执行命令
 cmake -DCMAKE_TOOLCHAIN_FILE=../imx6ull-toolchain.cmake ..
 make
]]

