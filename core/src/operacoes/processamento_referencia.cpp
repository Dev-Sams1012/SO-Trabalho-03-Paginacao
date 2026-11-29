#include "gerenciador_memoria.hpp"

#include <algorithm>
#include <stdexcept>

ResultadoPasso GerenciadorMemoria::processar_referencia(
    std::span<const ReferenciaPagina> referencias, std::size_t indice_referencia) {
    if (indice_referencia >= referencias.size()) {
        throw std::out_of_range("O índice da referência está fora do trace.");
    }
    if (indice_referencia != estado_.referencias_processadas) {
        throw std::invalid_argument("O índice deve corresponder à próxima referência.");
    }

    ResultadoPasso resultado{};
    resultado.referencia = referencias[indice_referencia];
    resultado.passo = indice_referencia + 1;

    auto& quadros = estado_.quadros;
    auto& estatisticas = estado_.estatisticas;
    const auto estatisticas_anteriores = estatisticas;
    const auto ordem_anterior = estado_.proxima_ordem_carregamento;
    const auto ponteiro_anterior = estado_.ponteiro_clock;
    std::optional<Quadro> quadro_anterior;
    std::vector<std::size_t> bits_r_alterados;

    const ContextoSubstituicao contexto{estado_, referencias, indice_referencia};
    const auto& estrategia = *estrategia_;

    try {
        ++estatisticas.total_referencias;
        estado_.referencias_processadas = resultado.passo;

        const auto pagina = std::optional{resultado.referencia.pagina};
        auto quadro = std::ranges::find(quadros, pagina, &Quadro::pagina);
        resultado.acerto = quadro != quadros.end();

        if (!resultado.acerto) {
            ++estatisticas.faltas_pagina;
            quadro = std::ranges::find(quadros, std::optional<std::size_t>{}, &Quadro::pagina);
            if (quadro == quadros.end()) {
                resultado.escolha_vitima = estrategia.escolher_vitima(contexto);
                const auto& escolha = *resultado.escolha_vitima;
                if (escolha.indice_vitima >= quadros.size()) {
                    throw std::out_of_range("O índice da vítima está fora dos quadros.");
                }
                quadro = quadros.begin() + static_cast<std::ptrdiff_t>(escolha.indice_vitima);
            }
        }

        resultado.indice_quadro = static_cast<std::size_t>(quadro - quadros.begin());
        quadro_anterior = *quadro;

        if (resultado.escolha_vitima) {
            const auto& escolha = *resultado.escolha_vitima;
            bits_r_alterados.reserve(escolha.quadros_para_zerar_r.size());
            for (const auto indice : escolha.quadros_para_zerar_r) {
                auto& examinado = quadros.at(indice);
                if (examinado.bit_referencia) {
                    bits_r_alterados.push_back(indice);
                    examinado.bit_referencia = false;
                }
            }

            if (escolha.novo_ponteiro_clock) {
                if (*escolha.novo_ponteiro_clock >= quadros.size()) {
                    throw std::out_of_range("O ponteiro Clock está fora dos quadros.");
                }
                estado_.ponteiro_clock = *escolha.novo_ponteiro_clock;
            }

            resultado.pagina_removida = quadro->pagina;
            resultado.escrita_disco = quadro->bit_modificacao;
            ++estatisticas.eviccoes;
            estatisticas.escritas_disco += resultado.escrita_disco;
        }

        if (!resultado.acerto) {
            *quadro = Quadro{
                .pagina = pagina,
                .ordem_carregamento = estado_.proxima_ordem_carregamento++
            };
            resultado.pagina_carregada = pagina;
        }
        quadro->bit_referencia = true;
        quadro->bit_modificacao |= resultado.referencia.acesso == TipoAcesso::escrita;
        quadro->ultimo_acesso = resultado.passo;
        ++quadro->acessos_desde_carga;

        resultado.atualizacao_estrategia = estrategia.finalizar_referencia(contexto);
        const auto& quadros_para_zerar = resultado.atualizacao_estrategia.quadros_para_zerar_r;
        // Valida todos os índices antes de aplicar os ajustes do hook.
        for (const auto indice : quadros_para_zerar) {
            static_cast<void>(quadros.at(indice));
        }
        for (const auto indice : quadros_para_zerar) {
            quadros[indice].bit_referencia = false;
        }
    } catch (...) {
        // Restaura apenas os dados alterados, sem copiar todos os quadros a cada passo.
        for (const auto indice : bits_r_alterados) {
            quadros[indice].bit_referencia = true;
        }
        if (quadro_anterior) {
            quadros[resultado.indice_quadro] = *quadro_anterior;
        }

        estatisticas = estatisticas_anteriores;
        estado_.referencias_processadas = indice_referencia;
        estado_.proxima_ordem_carregamento = ordem_anterior;
        estado_.ponteiro_clock = ponteiro_anterior;
        throw;
    }

    return resultado;
}
