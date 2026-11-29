#include "gerenciador_memoria.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
constexpr std::array trace{
    ReferenciaPagina{0, TipoAcesso::leitura},
    ReferenciaPagina{7, TipoAcesso::escrita},
    ReferenciaPagina{0, TipoAcesso::escrita},
    ReferenciaPagina{0, TipoAcesso::leitura},
    ReferenciaPagina{8, TipoAcesso::leitura},
    ReferenciaPagina{9, TipoAcesso::leitura}
};

void verificar(bool condicao, const char* mensagem) {
    if (!condicao) {
        throw std::runtime_error(mensagem);
    }
}

class EstrategiaDeTeste final : public IEstrategiaSubstituicao {
public:
    explicit EstrategiaDeTeste(bool falhar_no_hook = false)
        : falhar_no_hook_(falhar_no_hook) {}

    ResultadoEscolhaVitima escolher_vitima(const ContextoSubstituicao& contexto) const override {
        verificar(contexto.indice_referencia >= 4, "Estratégia chamada com quadro livre ou em acerto.");
        verificar(contexto.estado.quadros[0].pagina && contexto.estado.quadros[1].pagina,
                  "A escolha deve ocorrer com todos os quadros ocupados.");
        return {
            .indice_vitima = 0,
            .quadros_examinados = {0, 1},
            .quadros_para_zerar_r = {0, 1},
            .novo_ponteiro_clock = 1,
            .classe_nru_vitima = std::nullopt,
            .frequencia_vitima = contexto.estado.quadros[0].acessos_desde_carga
        };
    }

    ResultadoAtualizacaoEstrategia finalizar_referencia(
        const ContextoSubstituicao& contexto) const override {
        const auto passo = contexto.indice_referencia + 1;
        verificar(contexto.estado.referencias_processadas == passo &&
                      contexto.estado.estatisticas.total_referencias == passo,
                  "O hook deve receber as contagens atualizadas.");
        verificar(contexto.referencias.size() == trace.size(), "O contexto deve expor todo o trace.");

        if (passo == 3) {
            const auto& quadro = contexto.estado.quadros[0];
            verificar(quadro.bit_referencia && quadro.bit_modificacao && quadro.ultimo_acesso == 3,
                      "O hook deve observar os metadados atualizados no acerto.");
            return {{0}};
        }
        if (passo == 5) {
            verificar(contexto.estado.quadros[0].pagina == 8 &&
                          !contexto.estado.quadros[1].bit_referencia &&
                          contexto.estado.ponteiro_clock == 1,
                      "O hook deve observar o carregamento e os ajustes da escolha.");
            if (falhar_no_hook_) {
                // O primeiro índice é válido para verificar que o hook não aplica ajustes parciais.
                return {{1, 2}};
            }
        }

        return {};
    }

private:
    bool falhar_no_hook_;
};

void testar_fluxo() {
    GerenciadorMemoria memoria(2, std::make_unique<EstrategiaDeTeste>());
    const auto& estado = memoria.estado();
    verificar(estado.quadros.size() == 2 && !estado.quadros[0].pagina && !estado.quadros[1].pagina,
              "A memória deve começar com dois quadros vazios.");
    verificar(estado.estatisticas.taxa_faltas() == 0.0, "A taxa inicial deve ser zero.");

    const auto carga = memoria.processar_referencia(trace, 0);
    verificar(!carga.acerto && carga.passo == 1 && carga.indice_quadro == 0 &&
                  carga.referencia.pagina == 0 && carga.pagina_carregada == 0 &&
                  !carga.pagina_removida && !carga.escrita_disco && !carga.escolha_vitima,
              "A primeira falta deve carregar a página 0 no primeiro quadro livre.");
    verificar(estado.quadros[0].bit_referencia && !estado.quadros[0].bit_modificacao &&
                  estado.quadros[0].ordem_carregamento == 1 && estado.quadros[0].ultimo_acesso == 1 &&
                  estado.quadros[0].acessos_desde_carga == 1,
              "Os metadados da primeira carga estão incorretos.");
    verificar(memoria.conjunto_residente() == std::vector<std::optional<std::size_t>>{0, std::nullopt},
              "A consulta deve preservar a posição do quadro vazio.");

    const auto segunda_carga = memoria.processar_referencia(trace, 1);
    verificar(!segunda_carga.acerto && segunda_carga.indice_quadro == 1 &&
                  segunda_carga.pagina_carregada == 7 && !segunda_carga.escolha_vitima &&
                  estado.estatisticas.faltas_pagina == 2 && estado.estatisticas.eviccoes == 0 &&
                  estado.quadros[1].bit_modificacao && estado.ponteiro_clock == 0,
              "O carregamento em quadro livre não deve causar evicção nem mover o ponteiro.");

    const auto escrita = memoria.processar_referencia(trace, 2);
    verificar(escrita.acerto && escrita.indice_quadro == 0 &&
                  escrita.referencia.acesso == TipoAcesso::escrita && !escrita.pagina_carregada &&
                  !escrita.pagina_removida && !escrita.escolha_vitima && !escrita.escrita_disco &&
                  escrita.atualizacao_estrategia.quadros_para_zerar_r == std::vector<std::size_t>{0},
              "O acerto de escrita deve retornar os ajustes do hook.");
    verificar(!estado.quadros[0].bit_referencia && estado.quadros[0].bit_modificacao &&
                  estado.quadros[0].ordem_carregamento == 1 && estado.quadros[0].ultimo_acesso == 3 &&
                  estado.quadros[0].acessos_desde_carga == 2 && estado.estatisticas.faltas_pagina == 2 &&
                  estado.estatisticas.eviccoes == 0 && estado.estatisticas.escritas_disco == 0,
              "O acerto deve atualizar metadados e preservar as métricas de substituição.");

    const auto leitura = memoria.processar_referencia(trace, 3);
    verificar(leitura.acerto && estado.quadros[0].bit_referencia &&
                  estado.quadros[0].bit_modificacao && estado.quadros[0].acessos_desde_carga == 3,
              "Uma leitura deve reativar R e preservar M.");

    const auto troca = memoria.processar_referencia(trace, 4);
    verificar(!troca.acerto && troca.pagina_removida == 0 && troca.pagina_carregada == 8 &&
                  troca.escrita_disco && troca.escolha_vitima &&
                  troca.escolha_vitima->quadros_examinados == std::vector<std::size_t>{0, 1} &&
                  troca.escolha_vitima->frequencia_vitima == 3,
              "A evicção deve informar a escrita e a decisão da estratégia.");
    verificar(estado.estatisticas.eviccoes == 1 && estado.estatisticas.escritas_disco == 1 &&
                  estado.quadros[0].bit_referencia && !estado.quadros[0].bit_modificacao &&
                  estado.quadros[0].ordem_carregamento == 3 && estado.quadros[0].ultimo_acesso == 5 &&
                  estado.quadros[0].acessos_desde_carga == 1 && !estado.quadros[1].bit_referencia,
              "A nova residência deve reiniciar os metadados e aplicar os ajustes da estratégia.");

    const auto troca_limpa = memoria.processar_referencia(trace, 5);
    verificar(troca_limpa.pagina_removida == 8 && !troca_limpa.escrita_disco &&
                  estado.estatisticas.total_referencias == 6 && estado.estatisticas.faltas_pagina == 4 &&
                  estado.estatisticas.eviccoes == 2 && estado.estatisticas.escritas_disco == 1 &&
                  estado.quadros[1].bit_modificacao &&
                  std::abs(estado.estatisticas.taxa_faltas() - 200.0 / 3.0) < 1e-10,
              "A taxa e os contadores finais devem excluir a página modificada ainda residente.");
    verificar(memoria.conjunto_residente() == std::vector<std::optional<std::size_t>>{9, 7},
              "O conjunto residente final deve refletir a ordem dos quadros.");
}

void testar_restauracao() {
    GerenciadorMemoria memoria(2, std::make_unique<EstrategiaDeTeste>());
    for (std::size_t indice = 0; indice < 4; ++indice) {
        memoria.processar_referencia(trace, indice);
    }

    const auto snapshot = memoria.estado();
    const auto primeira = memoria.processar_referencia(trace, 4);
    memoria.restaurar_estado(snapshot);
    const auto& restaurado = memoria.estado();
    verificar(restaurado.estatisticas.total_referencias == 4 && restaurado.estatisticas.faltas_pagina == 2 &&
                  restaurado.estatisticas.eviccoes == 0 && restaurado.estatisticas.escritas_disco == 0 &&
                  restaurado.referencias_processadas == 4 && restaurado.proxima_ordem_carregamento == 3 &&
                  restaurado.ponteiro_clock == 0 && restaurado.quadros[0].pagina == 0 &&
                  restaurado.quadros[0].bit_referencia && restaurado.quadros[0].bit_modificacao &&
                  restaurado.quadros[0].ordem_carregamento == 1 && restaurado.quadros[0].ultimo_acesso == 4 &&
                  restaurado.quadros[0].acessos_desde_carga == 3 && restaurado.quadros[1].bit_referencia,
              "A restauração deve recuperar métricas, ponteiro e metadados.");

    const auto repetida = memoria.processar_referencia(trace, 4);
    verificar(repetida.pagina_removida == primeira.pagina_removida &&
                  repetida.pagina_carregada == primeira.pagina_carregada &&
                  repetida.escrita_disco == primeira.escrita_disco,
              "Reprocessar a referência após restaurar deve reproduzir a troca.");
}

void testar_falha_da_estrategia() {
    GerenciadorMemoria memoria(2, std::make_unique<EstrategiaDeTeste>(true));
    for (std::size_t indice = 0; indice < 4; ++indice) {
        memoria.processar_referencia(trace, indice);
    }

    bool rejeitou_ajuste = false;
    try {
        memoria.processar_referencia(trace, 4);
    } catch (const std::out_of_range&) {
        rejeitou_ajuste = true;
    }

    const auto& estado = memoria.estado();
    verificar(rejeitou_ajuste && estado.estatisticas.total_referencias == 4 &&
                  estado.estatisticas.faltas_pagina == 2 && estado.estatisticas.eviccoes == 0 &&
                  estado.estatisticas.escritas_disco == 0 && estado.referencias_processadas == 4 &&
                  estado.proxima_ordem_carregamento == 3 && estado.ponteiro_clock == 0 &&
                  memoria.conjunto_residente() == std::vector<std::optional<std::size_t>>{0, 7} &&
                  estado.quadros[0].bit_referencia && estado.quadros[0].bit_modificacao &&
                  estado.quadros[0].acessos_desde_carga == 3 && estado.quadros[1].bit_referencia,
              "Um ajuste inválido deve deixar o estado como antes da referência.");
}
}

int main(int argc, char** argv) {
    try {
        verificar(argc == 2, "Informe o cenário de teste.");
        const std::string_view cenario{argv[1]};
        if (cenario == "fluxo") {
            testar_fluxo();
        } else if (cenario == "restauracao") {
            testar_restauracao();
        } else if (cenario == "falha") {
            testar_falha_da_estrategia();
        } else {
            throw std::runtime_error("Cenário desconhecido.");
        }
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }

    return 0;
}
