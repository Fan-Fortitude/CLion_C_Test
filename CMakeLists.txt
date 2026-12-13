cmake_minimum_required(VERSION 3.31)
project(C_Test C)

set(CMAKE_C_STANDARD 99)

include_directories(crc_check)

# 引入 Algorithm 子目录，执行其中的 CMakeLists.txt
add_subdirectory(Algorithm)

add_executable(C_Test
        main.c
        crc_check/crc_check.c
        crc_check/crc_check.h
)

# 把 algorithm 库链接进主程序
target_link_libraries(C_Test PRIVATE algorithm)