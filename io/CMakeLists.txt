add_library(io STATIC
    src/argumentos_execucao.cpp
    src/leitor_trace.cpp
)
target_link_libraries(io PUBLIC core)
target_include_directories(io PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
