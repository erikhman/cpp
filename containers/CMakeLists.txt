add_library(vector INTERFACE)
target_include_directories(vector INTERFACE "${PROJECT_SOURCE_DIR}")

add_library(list INTERFACE)
target_include_directories(list INTERFACE "${PROJECT_SOURCE_DIR}")

add_library(binary_tree INTERFACE)
target_include_directories(binary_tree INTERFACE "${PROJECT_SOURCE_DIR}")

add_library(containers INTERFACE)
target_include_directories(containers INTERFACE "${PROJECT_SOURCE_DIR}")







# add_library (tree tree.cpp binary_tree.hpp)

# add_library (list list.cpp list.hpp)

# add_library (vector vector.cpp vector.hpp)


# target_link_libraries (tree t)

# target_link_libraries (demo list)

# target_link_libraries (demo vector)
