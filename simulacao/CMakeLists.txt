add_library(simulacao STATIC
    src/historico_simulacao.cpp
    src/simulacao.cpp
)
target_link_libraries(simulacao PUBLIC core algoritmos)
target_include_directories(simulacao PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
