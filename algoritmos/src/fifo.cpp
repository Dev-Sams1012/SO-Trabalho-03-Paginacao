#include "fifo.hpp"

ResultadoEscolhaVitima FIFO::escolher_vitima(const ContextoSubstituicao& contexto) const {
    const auto& quadros = contexto.estado.quadros;
    ResultadoEscolhaVitima resultado{};
    resultado.quadros_examinados.reserve(quadros.size());

    for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
        resultado.quadros_examinados.push_back(indice);
        if (quadros[indice].ordem_carregamento < quadros[resultado.indice_vitima].ordem_carregamento) {
            resultado.indice_vitima = indice;
        }
    }

    return resultado;
}
