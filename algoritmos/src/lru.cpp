#include "lru.hpp"

#include <tuple>

#include "selecao_comum.hpp"

ResultadoEscolhaVitima LRU::escolher_vitima(const ContextoSubstituicao &contexto) const {
  // Fase de seleção: compara o último acesso; a carga mais antiga desempata.
  return algoritmos::detalhes::selecionar_melhor_quadro(
      contexto, [](const Quadro &candidato, const Quadro &vitima) {
        return std::tie(candidato.ultimo_acesso, candidato.ordem_carregamento) <
               std::tie(vitima.ultimo_acesso, vitima.ordem_carregamento);
      });
}
