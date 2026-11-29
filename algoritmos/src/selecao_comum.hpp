#pragma once

#include <cstddef>

#include "contexto_substituicao.hpp"
#include "resultados/resultado_escolha_vitima.hpp"

namespace algoritmos::detalhes {

// Compartilha a varredura; cada algoritmo define apenas quando um quadro
// candidato deve substituir a vítima atual.
template <typename DeveSubstituir>
ResultadoEscolhaVitima selecionar_melhor_quadro(const ContextoSubstituicao &contexto,
                                                 DeveSubstituir deve_substituir) {
  const auto &quadros = contexto.estado.quadros;
  ResultadoEscolhaVitima resultado{};
  resultado.quadros_examinados.reserve(quadros.size());

  for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
    resultado.quadros_examinados.push_back(indice);
    if (deve_substituir(quadros[indice], quadros[resultado.indice_vitima])) {
      resultado.indice_vitima = indice;
    }
  }

  return resultado;
}

} // namespace algoritmos::detalhes
