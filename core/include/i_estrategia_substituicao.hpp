#pragma once

#include "contexto_substituicao.hpp"
#include "resultados/resultado_atualizacao_estrategia.hpp"
#include "resultados/resultado_escolha_vitima.hpp"

class IEstrategiaSubstituicao {
public:
    virtual ~IEstrategiaSubstituicao() = default;

    // Chamado quando todos os quadros estão ocupados. O gerenciador aplica a decisão.
    [[nodiscard]] virtual ResultadoEscolhaVitima escolher_vitima(
        const ContextoSubstituicao& contexto) const = 0;

    // Chamado após a atualização do quadro e da contagem da referência corrente.
    [[nodiscard]] virtual ResultadoAtualizacaoEstrategia finalizar_referencia(
        const ContextoSubstituicao&) const {
        return {};
    }
};
