# 目标系统名称
set(CMAKE_SYSTEM_NAME Linux)
# 目标架构
set(CMAKE_SYSTEM_PROCESSOR arm)

# 填写您实际的工具链安装目录（bin文件夹的上一级）
# 如果在 /usr/bin 目录下，可以直接写 /usr
set(TOOLCHAIN_DIR "/usr")

# 填写编译器前缀
set(COMPILER_PREFIX "arm-linux-gnueabihf-")

# 指定 C 和 C++ 编译器
set(CMAKE_C_COMPILER ${TOOLCHAIN_DIR}/bin/${COMPILER_PREFIX}gcc)
set(CMAKE_CXX_COMPILER ${TOOLCHAIN_DIR}/bin/${COMPILER_PREFIX}g++)

# 检索路径设置（避免混淆主机的库）
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)