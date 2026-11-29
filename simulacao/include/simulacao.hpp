#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "gerenciador_memoria.hpp"
#include "historico_simulacao.hpp"
#include "modelos/algoritmo_substituicao.hpp"
#include "resultado_execucao.hpp"

class Simulacao {
public:
    using CriarEstrategia = std::unique_ptr<IEstrategiaSubstituicao> (*)(AlgoritmoSubstituicao);

    Simulacao(std::size_t quantidade_quadros, AlgoritmoSubstituicao algoritmo,
              std::vector<ReferenciaPagina> referencias, CriarEstrategia criar_estrategia);

    bool avancar();
    bool voltar();
    void reiniciar();
    ResultadoExecucao executar_tudo();

    [[nodiscard]] const EstadoMemoria& estado() const;
    [[nodiscard]] const EstatisticasPaginacao& estatisticas() const;
    [[nodiscard]] std::size_t passo_atual() const;
    [[nodiscard]] std::size_t total_passos() const;

    // As consultas apontam para o último passo executado, ou nullptr no passo zero.
    // Os ponteiros são válidos até a próxima operação de navegação.
    [[nodiscard]] const ReferenciaPagina* referencia_atual() const;
    [[nodiscard]] const ResultadoPasso* ultimo_resultado() const;

private:
    std::vector<ReferenciaPagina> referencias_;
    GerenciadorMemoria gerenciador_;
    EstadoMemoria estado_inicial_;
    HistoricoSimulacao historico_;
};
