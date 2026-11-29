#pragma once

#include <cstddef>
#include <vector>

struct ResultadoAtualizacaoEstrategia {
    // O NRU solicita o reset de R após cada quarta referência e preserva M.
    std::vector<std::size_t> quadros_para_zerar_r;
};
