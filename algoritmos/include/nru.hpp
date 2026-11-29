#pragma once

#include "i_estrategia_substituicao.hpp"

class NRU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;

  ResultadoAtualizacaoEstrategia
  finalizar_referencia(const ContextoSubstituicao &contexto) const override;
};
