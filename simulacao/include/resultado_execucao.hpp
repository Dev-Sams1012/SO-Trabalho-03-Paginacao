#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "resultados/estatisticas_paginacao.hpp"

struct ResultadoExecucao {
  EstatisticasPaginacao estatisticas;
  // Mantém a ordem dos quadros; std::nullopt representa um quadro livre.
  std::vector<std::optional<std::size_t>> conjunto_residente;
};
