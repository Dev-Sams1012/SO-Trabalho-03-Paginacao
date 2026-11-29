#pragma once

#include "i_estrategia_substituicao.hpp"

class FIFO final : public IEstrategiaSubstituicao {
public:
    [[nodiscard]] ResultadoEscolhaVitima escolher_vitima(
        const ContextoSubstituicao& contexto) const override;
};
