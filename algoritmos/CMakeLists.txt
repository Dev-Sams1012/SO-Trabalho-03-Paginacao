add_library(algoritmos INTERFACE)
target_link_libraries(algoritmos INTERFACE core)
target_include_directories(algoritmos INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
