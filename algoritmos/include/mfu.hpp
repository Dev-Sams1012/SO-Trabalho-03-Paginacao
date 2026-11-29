#pragma once

#include "i_estrategia_substituicao.hpp"

// Substitui a página com mais acessos desde a carga; desempata pela mais antiga.
class MFU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
