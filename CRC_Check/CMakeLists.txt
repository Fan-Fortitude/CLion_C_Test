add_library(crc_check STATIC
    crc_check.c
    crc_check.h
)

target_include_directories(crc_check PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)