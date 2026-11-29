#pragma once

#include <memory>

#include "i_estrategia_substituicao.hpp"
#include "modelos/algoritmo_substituicao.hpp"

class FabricaAlgoritmos {
public:
    // A CLI e a TUI injetam esta função na Simulacao, que cria a estratégia
    // do algoritmo selecionado e transfere sua posse ao GerenciadorMemoria.
    [[nodiscard]] static std::unique_ptr<IEstrategiaSubstituicao> criar(
        AlgoritmoSubstituicao algoritmo);
};
