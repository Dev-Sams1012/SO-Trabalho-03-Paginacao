#pragma once

#include "i_estrategia_substituicao.hpp"

// Escolhe a página da menor classe R/M e solicita o reset periódico de R.
class NRU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;

  ResultadoAtualizacaoEstrategia
  finalizar_referencia(const ContextoSubstituicao &contexto) const override;
};
