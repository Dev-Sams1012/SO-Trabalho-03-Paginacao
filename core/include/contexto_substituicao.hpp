#pragma once

#include <cstddef>
#include <span>

#include "modelos/estado_memoria.hpp"
#include "modelos/referencia_pagina.hpp"

// Visão temporária para uma chamada da estratégia. O trace inclui acessos futuros.
struct ContextoSubstituicao {
    const EstadoMemoria& estado;
    std::span<const ReferenciaPagina> referencias;
    std::size_t indice_referencia; // Índice no trace a partir de 0.
};
