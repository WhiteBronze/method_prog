cmake_minimum_required(VERSION 3.10)
project(pseudo_random_generated CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

set(CMAKE_CXX_FLAGS_RELEASE "-O2")

file(MAKE_DIRECTORY "${CMAKE_SOURCE_DIR}/output")

add_executable(pseudo_random_generator
    main.cpp
    src/lcg.cpp
    src/xorshift.cpp
    src/lfg.cpp
    src/stats.cpp
    src/nist.cpp
)

target_include_directories(pseudo_random_generator PRIVATE src)

target_compile_definitions(pseudo_random_generator PRIVATE
    OUTPUT_DIR="${CMAKE_SOURCE_DIR}/output/"
)