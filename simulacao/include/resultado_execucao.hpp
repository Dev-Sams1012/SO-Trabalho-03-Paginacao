#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "resultados/estatisticas_paginacao.hpp"

struct ResultadoExecucao {
    EstatisticasPaginacao estatisticas;
    std::vector<std::optional<std::size_t>> conjunto_residente;
};
