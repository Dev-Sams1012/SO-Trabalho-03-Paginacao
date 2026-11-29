#pragma once

#include <cstddef>
#include <vector>

#include "modelos/quadro.hpp"
#include "resultados/estatisticas_paginacao.hpp"

// A cópia do estado preserva todos os metadados necessários para retomar o
// trace.
struct EstadoMemoria {
  std::vector<Quadro> quadros;
  EstatisticasPaginacao estatisticas;
  std::size_t referencias_processadas{0}; // Também determina o índice da próxima referência.
  std::size_t proxima_ordem_carregamento{1}; // Ordem cronológica das cargas.
  std::size_t ponteiro_clock{0}; // Próximo quadro que o Clock examina.
};
