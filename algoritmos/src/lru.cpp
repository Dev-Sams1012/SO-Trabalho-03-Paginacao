#include "lru.hpp"

#include <tuple>

ResultadoEscolhaVitima LRU::escolher_vitima(const ContextoSubstituicao &contexto) const {
  const auto &quadros = contexto.estado.quadros;
  ResultadoEscolhaVitima resultado{};
  resultado.quadros_examinados.reserve(quadros.size());

  for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
    resultado.quadros_examinados.push_back(indice);
    const auto &candidato = quadros[indice];
    const auto &vitima = quadros[resultado.indice_vitima];
    // A ordem de carga resolve empates no último acesso.
    if (std::tie(candidato.ultimo_acesso, candidato.ordem_carregamento) <
        std::tie(vitima.ultimo_acesso, vitima.ordem_carregamento)) {
      resultado.indice_vitima = indice;
    }
  }

  return resultado;
}
