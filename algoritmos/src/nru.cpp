#include "nru.hpp"

namespace {
unsigned int classe_nru(const Quadro& quadro) {
    return 2u * quadro.bit_referencia + quadro.bit_modificacao;
}
}

ResultadoEscolhaVitima NRU::escolher_vitima(const ContextoSubstituicao& contexto) const {
    const auto& quadros = contexto.estado.quadros;
    ResultadoEscolhaVitima resultado{};
    resultado.quadros_examinados.reserve(quadros.size());
    auto classe_vitima = classe_nru(quadros.front());

    for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
        resultado.quadros_examinados.push_back(indice);
        const auto& candidato = quadros[indice];
        const auto classe = classe_nru(candidato);
        if (classe < classe_vitima ||
            (classe == classe_vitima &&
             candidato.ordem_carregamento < quadros[resultado.indice_vitima].ordem_carregamento)) {
            resultado.indice_vitima = indice;
            classe_vitima = classe;
        }
    }

    resultado.classe_nru_vitima = classe_vitima;
    return resultado;
}

ResultadoAtualizacaoEstrategia NRU::finalizar_referencia(
    const ContextoSubstituicao& contexto) const {
    ResultadoAtualizacaoEstrategia resultado{};
    const auto total = contexto.estado.referencias_processadas;
    if (total == 0 || total % 4 != 0) {
        return resultado;
    }

    const auto& quadros = contexto.estado.quadros;
    for (std::size_t indice = 0; indice < quadros.size(); ++indice) {
        if (quadros[indice].pagina && quadros[indice].bit_referencia) {
            resultado.quadros_para_zerar_r.push_back(indice);
        }
    }

    return resultado;
}
