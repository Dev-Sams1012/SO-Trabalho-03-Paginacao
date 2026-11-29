add_library(algoritmos STATIC
    src/fifo.cpp
    src/lru.cpp
)
target_link_libraries(algoritmos PUBLIC core)
target_include_directories(algoritmos PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
