cmake_minimum_required(VERSION 3.15)
project(my_malloc
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(my_malloc STATIC
    my_allocator.c
    my_malloc.c
)

# 查找 pthread 库支持
find_package(Threads REQUIRED)

add_executable(test
    test.c
)

# 链接各个目标
target_link_libraries(test
    my_malloc
    Threads::Threads
)

