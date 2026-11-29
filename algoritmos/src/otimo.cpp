#include "otimo.hpp"

#include <algorithm>

ResultadoEscolhaVitima Otimo::escolher_vitima(const ContextoSubstituicao &contexto) const {
  const auto &quadros = contexto.estado.quadros;

  // Fase de preparação: limita a busca às referências após a atual.
  const auto referencias_futuras = contexto.referencias.subspan(contexto.indice_referencia + 1);
  ResultadoEscolhaVitima resultado{};
  resultado.quadros_examinados.reserve(quadros.size());
  auto uso_da_vitima = referencias_futuras.begin();

  // Fase de busca: escolhe o uso futuro mais distante; end() representa ausência de novo uso.
  for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
    resultado.quadros_examinados.push_back(indice);
    const auto &candidato = quadros[indice];
    const auto proximo_uso =
        std::ranges::find(referencias_futuras, *candidato.pagina, &ReferenciaPagina::pagina);

    // Fase de desempate: entre páginas com o mesmo próximo uso, remove a mais antiga.
    if (proximo_uso > uso_da_vitima ||
        (proximo_uso == uso_da_vitima &&
         candidato.ordem_carregamento < quadros[resultado.indice_vitima].ordem_carregamento)) {
      resultado.indice_vitima = indice;
      uso_da_vitima = proximo_uso;
    }
  }

  return resultado;
}
