add_library(core STATIC
    src/gerenciador_memoria.cpp
    src/operacoes/processamento_referencia.cpp
    src/operacoes/calculo_estatisticas.cpp
)
target_include_directories(core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
