#include "lfu.hpp"

ResultadoEscolhaVitima LFU::escolher_vitima(const ContextoSubstituicao &contexto) const {
  const auto &quadros = contexto.estado.quadros;
  ResultadoEscolhaVitima resultado{};
  resultado.quadros_examinados.reserve(quadros.size());

  for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
    resultado.quadros_examinados.push_back(indice);
    const auto &candidato = quadros[indice];
    const auto &vitima = quadros[resultado.indice_vitima];
    // Em empate de frequência, mantém a política comum de remover a mais antiga.
    if (candidato.acessos_desde_carga < vitima.acessos_desde_carga ||
        (candidato.acessos_desde_carga == vitima.acessos_desde_carga &&
         candidato.ordem_carregamento < vitima.ordem_carregamento)) {
      resultado.indice_vitima = indice;
    }
  }

  resultado.frequencia_vitima = quadros[resultado.indice_vitima].acessos_desde_carga;
  return resultado;
}
