#pragma once

#include "i_estrategia_substituicao.hpp"

class Clock final : public IEstrategiaSubstituicao {
public:
    [[nodiscard]] ResultadoEscolhaVitima escolher_vitima(
        const ContextoSubstituicao& contexto) const override;
};
