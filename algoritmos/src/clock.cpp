#include "clock.hpp"

ResultadoEscolhaVitima Clock::escolher_vitima(const ContextoSubstituicao &contexto) const {
  const auto &quadros = contexto.estado.quadros;
  // Simula os resets localmente; o gerenciador aplica os índices retornados.
  std::vector<bool> bits_r;
  bits_r.reserve(quadros.size());
  for (const auto &quadro : quadros) {
    bits_r.push_back(quadro.bit_referencia);
  }

  ResultadoEscolhaVitima resultado{};
  auto indice = contexto.estado.ponteiro_clock;
  while (bits_r[indice]) {
    resultado.quadros_examinados.push_back(indice);
    resultado.quadros_para_zerar_r.push_back(indice);
    bits_r[indice] = false;
    indice = (indice + 1) % quadros.size();
  }

  resultado.quadros_examinados.push_back(indice);
  resultado.indice_vitima = indice;
  resultado.novo_ponteiro_clock = (indice + 1) % quadros.size();
  return resultado;
}
