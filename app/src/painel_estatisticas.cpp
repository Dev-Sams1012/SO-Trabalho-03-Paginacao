#include "painel_estatisticas.hpp"

#include <iomanip>
#include <sstream>
#include <string>

#include "resultados/estatisticas_paginacao.hpp"

ftxui::Element renderizar_estatisticas(const EstatisticasPaginacao &estatisticas) {
  using namespace ftxui;
  std::ostringstream taxa;
  taxa << std::fixed << std::setprecision(2) << estatisticas.taxa_faltas() << '%';

  return window(text("Estatísticas acumuladas") | bold,
                vbox({text("Referências: " + std::to_string(estatisticas.total_referencias)),
                      text("Faltas de página: " + std::to_string(estatisticas.faltas_pagina) +
                           " (" + taxa.str() + ")"),
                      text("Evicções: " + std::to_string(estatisticas.eviccoes)),
                      text("Escritas em disco: " + std::to_string(estatisticas.escritas_disco))}));
}
