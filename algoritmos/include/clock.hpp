#pragma once

#include "i_estrategia_substituicao.hpp"

// Concede uma segunda chance às páginas com bit R ativo e percorre os quadros
// circularmente a partir do ponteiro Clock.
class Clock final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
