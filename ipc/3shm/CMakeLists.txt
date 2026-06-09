cmake_minimum_required(VERSION 3.10)

project(3shm)

file(GLOB MAIN_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
add_executable(3shm ${MAIN_SRC})

target_link_libraries(3shm rt)
#[[执行命令
 cmake -DCMAKE_TOOLCHAIN_FILE=../imx6ull-toolchain.cmake ..
 make
]]

