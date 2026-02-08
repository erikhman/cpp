add_subdirectory(details)

add_library(type_erasure INTERFACE)
target_include_directories(tranform_iterator INTERFACE "${PROJECT_SOURCE_DIR}")