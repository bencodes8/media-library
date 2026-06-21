cmake_minimum_required(VERSION 3.16)
project(media_library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(media_library)
target_sources(media_library
    PRIVATE
        src/main.cpp
        src/library.cpp
        src/items.cpp
        src/media_item.cpp
)
target_compile_options(media_library 
    PRIVATE -Wall -Wextra -Wpedantic
)

target_include_directories(media_library PRIVATE include)

# unit tests
enable_testing()
add_executable(unit_tests
    tests/tests.cpp
    src/media_item.cpp
    src/items.cpp
    src/library.cpp
)
target_compile_options(unit_tests 
    PRIVATE -Wall -Wextra -Wpedantic
)
target_include_directories(unit_tests PRIVATE include tests)
add_test(NAME unit_tests COMMAND unit_tests)
