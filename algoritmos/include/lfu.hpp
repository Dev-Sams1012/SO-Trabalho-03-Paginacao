#pragma once

#include "i_estrategia_substituicao.hpp"

class LFU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
