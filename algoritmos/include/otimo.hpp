#pragma once

#include "i_estrategia_substituicao.hpp"

// Usa o restante do trace para remover a página cujo próximo uso está mais distante.
class Otimo final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
