#include "clock.hpp"

ResultadoEscolhaVitima Clock::escolher_vitima(const ContextoSubstituicao &contexto) const {
  const auto &quadros = contexto.estado.quadros;

  // Fase de preparação: copia R para simular a segunda chance sem alterar o estado.
  std::vector<bool> bits_r;
  bits_r.reserve(quadros.size());
  for (const auto &quadro : quadros) {
    bits_r.push_back(quadro.bit_referencia);
  }

  ResultadoEscolhaVitima resultado{};
  resultado.quadros_examinados.reserve(quadros.size() + 1);
  auto indice = contexto.estado.ponteiro_clock;

  // Fase de busca: zera R ao passar e para no primeiro quadro que já tinha R=0.
  while (bits_r[indice]) {
    resultado.quadros_examinados.push_back(indice);
    resultado.quadros_para_zerar_r.push_back(indice);
    bits_r[indice] = false;
    indice = (indice + 1) % quadros.size();
  }

  // Fase de resultado: registra a vítima e o próximo ponto de partida.
  resultado.quadros_examinados.push_back(indice);
  resultado.indice_vitima = indice;
  resultado.novo_ponteiro_clock = (indice + 1) % quadros.size();
  return resultado;
}
