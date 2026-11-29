#include "resultados/estatisticas_paginacao.hpp"

double EstatisticasPaginacao::taxa_faltas() const {
    if (total_referencias == 0) {
        return 0.0;
    }

    return 100.0 * static_cast<double>(faltas_pagina) / static_cast<double>(total_referencias);
}
