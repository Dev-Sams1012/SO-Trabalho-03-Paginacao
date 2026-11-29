#pragma once

#include "i_estrategia_substituicao.hpp"

// Substitui a página com menos acessos desde a carga; desempata pela mais antiga.
class LFU final : public IEstrategiaSubstituicao {
public:
  ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao &contexto) const override;
};
