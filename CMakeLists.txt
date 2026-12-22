cmake_minimum_required(VERSION 3.16)

project(ForgeDB LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(forgedb
    src/main.cpp
    src/tokenizer/tokenizer.cpp
)

target_include_directories(forgedb PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)