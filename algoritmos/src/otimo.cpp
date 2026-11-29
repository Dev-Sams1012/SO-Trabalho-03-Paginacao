#include "otimo.hpp"

#include <algorithm>

ResultadoEscolhaVitima Otimo::escolher_vitima(const ContextoSubstituicao& contexto) const {
    const auto& quadros = contexto.estado.quadros;
    const auto referencias_futuras = contexto.referencias.subspan(contexto.indice_referencia + 1);
    ResultadoEscolhaVitima resultado{};
    resultado.quadros_examinados.reserve(quadros.size());

    auto uso_da_vitima = referencias_futuras.begin();
    for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
        resultado.quadros_examinados.push_back(indice);
        const auto& candidato = quadros[indice];
        const auto proximo_uso = std::ranges::find(
            referencias_futuras, *candidato.pagina, &ReferenciaPagina::pagina);

        // Quando não há uso futuro, end() fica depois de qualquer uso encontrado.
        if (proximo_uso > uso_da_vitima ||
            (proximo_uso == uso_da_vitima &&
             candidato.ordem_carregamento < quadros[resultado.indice_vitima].ordem_carregamento)) {
            resultado.indice_vitima = indice;
            uso_da_vitima = proximo_uso;
        }
    }

    return resultado;
}
