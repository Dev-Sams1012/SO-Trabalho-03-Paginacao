#include "nru.hpp"

#include "selecao_comum.hpp"

namespace {
unsigned int classe_nru(const Quadro &quadro) {
  // As classes em ordem crescente são 0: R0/M0, 1: R0/M1, 2: R1/M0 e 3: R1/M1.
  return 2u * quadro.bit_referencia + quadro.bit_modificacao;
}
} // namespace

ResultadoEscolhaVitima NRU::escolher_vitima(const ContextoSubstituicao &contexto) const {
  // Fase de seleção: escolhe a menor classe R/M e desempata pela carga mais antiga.
  auto resultado = algoritmos::detalhes::selecionar_melhor_quadro(
      contexto, [](const Quadro &candidato, const Quadro &vitima) {
        const auto classe_candidata = classe_nru(candidato);
        const auto classe_atual = classe_nru(vitima);
        return classe_candidata < classe_atual ||
               (classe_candidata == classe_atual &&
                candidato.ordem_carregamento < vitima.ordem_carregamento);
      });

  // Fase de registro: guarda a classe da vítima para exibição.
  const auto &vitima = contexto.estado.quadros[resultado.indice_vitima];
  resultado.classe_nru_vitima = classe_nru(vitima);
  return resultado;
}

ResultadoAtualizacaoEstrategia
NRU::finalizar_referencia(const ContextoSubstituicao &contexto) const {
  ResultadoAtualizacaoEstrategia resultado{};
  const auto total = contexto.estado.referencias_processadas;
  // Fase de agendamento: solicita o reset periódico de R após cada quatro referências.
  if (total == 0 || total % 4 != 0) {
    return resultado;
  }

  // Fase de atualização: solicita zerar R dos quadros ocupados; M é preservado.
  const auto &quadros = contexto.estado.quadros;
  for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
    if (quadros[indice].pagina && quadros[indice].bit_referencia) {
      resultado.quadros_para_zerar_r.push_back(indice);
    }
  }

  return resultado;
}
