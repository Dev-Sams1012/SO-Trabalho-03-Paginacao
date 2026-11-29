#pragma once

#include <cstddef>
#include <optional>
#include <vector>

struct ResultadoEscolhaVitima {
  // Índices sempre se referem à posição no vetor de quadros do estado.
  std::size_t indice_vitima;
  std::vector<std::size_t> quadros_examinados;
  std::vector<std::size_t> quadros_para_zerar_r;
  // No Clock, aponta para o quadro seguinte ao da vítima, em ordem circular.
  std::optional<std::size_t> novo_ponteiro_clock;
  // Preenchidos apenas pelas estratégias correspondentes.
  std::optional<unsigned int> classe_nru_vitima;
  std::optional<std::size_t> frequencia_vitima;
};
