cmake_minimum_required(VERSION 3.31)

project(C_Test LANGUAGES C)

# C语言标准配置
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# 添加子模块
#add_subdirectory(FreeRTOS)
add_subdirectory(Algorithm)

# 创建可执行程序
add_executable(C_Test
        main.c
)

# 配置头文件搜索路径
target_include_directories(C_Test PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/CRC_Check
)

# 链接子模块库
target_link_libraries(C_Test PRIVATE
#        FreeRTOS
        algorithm
)