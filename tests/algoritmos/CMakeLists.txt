add_executable(teste_fifo_lru teste_fifo_lru.cpp)
target_link_libraries(teste_fifo_lru PRIVATE algoritmos)

add_test(NAME algoritmos.fifo COMMAND teste_fifo_lru fifo)
add_test(NAME algoritmos.lru COMMAND teste_fifo_lru lru)
add_test(NAME algoritmos.lru_acerto COMMAND teste_fifo_lru lru_acerto)
