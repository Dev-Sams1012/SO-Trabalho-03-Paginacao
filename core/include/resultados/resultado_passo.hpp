#pragma once

#include <cstddef>
#include <optional>

#include "modelos/referencia_pagina.hpp"
#include "resultados/resultado_atualizacao_estrategia.hpp"
#include "resultados/resultado_escolha_vitima.hpp"

struct ResultadoPasso {
    ReferenciaPagina referencia;
    std::size_t passo; // A primeira referência corresponde ao passo 1.
    bool acerto;
    std::size_t indice_quadro;
    std::optional<std::size_t> pagina_carregada;
    std::optional<std::size_t> pagina_removida;
    bool escrita_disco;
    std::optional<ResultadoEscolhaVitima> escolha_vitima;
    ResultadoAtualizacaoEstrategia atualizacao_estrategia;
};
