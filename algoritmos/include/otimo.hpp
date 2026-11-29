#pragma once

#include "i_estrategia_substituicao.hpp"

class Otimo final : public IEstrategiaSubstituicao {
public:
    [[nodiscard]] ResultadoEscolhaVitima escolher_vitima(
        const ContextoSubstituicao& contexto) const override;
};
