#pragma once

#include "i_estrategia_substituicao.hpp"

// Substitui a página cujo último acesso ocorreu há mais tempo.
class LRU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
