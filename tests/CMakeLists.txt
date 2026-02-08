add_executable(unit_tests test_main.cpp)
target_link_libraries(unit_tests PUBLIC doctest::doctest)

target_include_directories(unit_tests PUBLIC ${PROJECT_SOURCE_DIR})


add_subdirectory(tree_test)
add_subdirectory(vector_test)


