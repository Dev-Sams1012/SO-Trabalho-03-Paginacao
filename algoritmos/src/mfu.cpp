#include "mfu.hpp"

#include "selecao_comum.hpp"

ResultadoEscolhaVitima MFU::escolher_vitima(const ContextoSubstituicao &contexto) const {
  // Fase de seleção: prioriza a maior frequência e desempata pela carga mais antiga.
  auto resultado = algoritmos::detalhes::selecionar_melhor_quadro(
      contexto, [](const Quadro &candidato, const Quadro &vitima) {
        return candidato.acessos_desde_carga > vitima.acessos_desde_carga ||
               (candidato.acessos_desde_carga == vitima.acessos_desde_carga &&
                candidato.ordem_carregamento < vitima.ordem_carregamento);
      });

  // Fase de registro: expõe a frequência escolhida para a interface.
  const auto &quadros = contexto.estado.quadros;
  resultado.frequencia_vitima = quadros[resultado.indice_vitima].acessos_desde_carga;
  return resultado;
}
