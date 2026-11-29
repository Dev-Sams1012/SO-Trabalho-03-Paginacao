#pragma once

#include <cstddef>
#include <memory>
#include <optional>
#include <span>
#include <vector>

#include "i_estrategia_substituicao.hpp"
#include "modelos/estado_memoria.hpp"
#include "modelos/referencia_pagina.hpp"
#include "resultados/resultado_passo.hpp"

class GerenciadorMemoria {
public:
    // Requer pelo menos um quadro e uma estratégia válida.
    GerenciadorMemoria(std::size_t quantidade_quadros,
                       std::unique_ptr<IEstrategiaSubstituicao> estrategia);

    // Processa a próxima referência. O índice deve existir no trace e corresponder
    // à quantidade de referências já processadas.
    ResultadoPasso processar_referencia(std::span<const ReferenciaPagina> referencias,
                                        std::size_t indice_referencia);

    [[nodiscard]] const EstadoMemoria& estado() const;

    // Restaura um snapshot da mesma simulação e do mesmo trace.
    void restaurar_estado(EstadoMemoria estado);

    // A posição no vetor corresponde ao índice do quadro.
    [[nodiscard]] std::vector<std::optional<std::size_t>> conjunto_residente() const;

private:
    EstadoMemoria estado_;
    std::unique_ptr<IEstrategiaSubstituicao> estrategia_;
};
