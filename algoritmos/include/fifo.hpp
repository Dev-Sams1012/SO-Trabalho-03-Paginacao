#pragma once

#include "i_estrategia_substituicao.hpp"

// Substitui a página carregada há mais tempo.
class FIFO final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
