cmake_minimum_required(VERSION 3.28)
project(cpp VERSION 0.0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED True)

add_compile_options(
    # -Werror
    -pedantic-errors

    -Wall
    -Wextra
    -Wpedantic

    -Wcast-align
    -Wcast-qual
    -Wconversion
    -Wctor-dtor-privacy
    -Wfloat-equal
    -Wnon-virtual-dtor
    -Wold-style-cast
    -Woverloaded-virtual
    -Wredundant-decls
    -Wsign-conversion
    -Wsign-promo
)

find_package(Boost 1.85.0)

find_package(OpenCV REQUIRED)

include(FetchContent)

FetchContent_Declare(
    doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.11 
)

FetchContent_MakeAvailable(doctest)

add_subdirectory(algorithm)

add_subdirectory(containers)

add_subdirectory(transform_iterator)

add_subdirectory(type_erasure)

add_subdirectory(type_traits)

add_subdirectory(threadsafe)

add_subdirectory(tests)

add_subdirectory(utility)

add_executable(main main.cpp)

target_include_directories(main PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_include_directories(main PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(main ${OpenCV_LIBS})