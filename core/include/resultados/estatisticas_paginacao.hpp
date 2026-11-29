#pragma once

#include <cstddef>

struct EstatisticasPaginacao {
    std::size_t total_referencias{0};
    std::size_t faltas_pagina{0};
    std::size_t eviccoes{0};
    std::size_t escritas_disco{0};

    // Percentual de faltas. Retorna zero quando ainda não houve referências.
    [[nodiscard]] double taxa_faltas() const;
};
