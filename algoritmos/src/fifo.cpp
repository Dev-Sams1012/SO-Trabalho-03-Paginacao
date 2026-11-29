#include "fifo.hpp"

#include "selecao_comum.hpp"

ResultadoEscolhaVitima FIFO::escolher_vitima(const ContextoSubstituicao &contexto) const {
  // Fase de seleção: remove o quadro carregado há mais tempo.
  return algoritmos::detalhes::selecionar_melhor_quadro(
      contexto, [](const Quadro &candidato, const Quadro &vitima) {
        return candidato.ordem_carregamento < vitima.ordem_carregamento;
      });
}
