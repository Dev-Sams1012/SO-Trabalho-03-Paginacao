#include "fifo.hpp"
#include "gerenciador_memoria.hpp"
#include "lru.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
void verificar(bool condicao, const char* mensagem) {
    if (!condicao) {
        throw std::runtime_error(mensagem);
    }
}

void verificar_escolha(const IEstrategiaSubstituicao& estrategia, const EstadoMemoria& estado,
                       std::size_t vitima_esperada) {
    const ContextoSubstituicao contexto{estado, {}, 0};
    const auto resultado = estrategia.escolher_vitima(contexto);
    verificar(resultado.indice_vitima == vitima_esperada, "Índice da vítima incorreto.");
    verificar(resultado.quadros_examinados == std::vector<std::size_t>{0, 1, 2},
              "A estratégia deve examinar todos os quadros na ordem dos índices.");
    verificar(resultado.quadros_para_zerar_r.empty() && !resultado.novo_ponteiro_clock &&
                  !resultado.classe_nru_vitima && !resultado.frequencia_vitima,
              "A escolha deve conter apenas os dados pertinentes à estratégia.");
}

void testar_fifo() {
    EstadoMemoria estado{};
    estado.quadros = {
        {.pagina = 7, .ordem_carregamento = 2, .ultimo_acesso = 2},
        {.pagina = 0, .ordem_carregamento = 1, .ultimo_acesso = 4},
        {.pagina = 4, .ordem_carregamento = 3, .ultimo_acesso = 3}
    };

    const FIFO fifo;
    verificar_escolha(fifo, estado, 1);

    // Em empate total, mantém o primeiro quadro examinado.
    estado.quadros[0].ordem_carregamento = 1;
    verificar_escolha(fifo, estado, 0);
}

void testar_lru() {
    EstadoMemoria estado{};
    estado.quadros = {
        {.pagina = 7, .ordem_carregamento = 3, .ultimo_acesso = 4},
        {.pagina = 0, .ordem_carregamento = 1, .ultimo_acesso = 5},
        {.pagina = 4, .ordem_carregamento = 2, .ultimo_acesso = 2}
    };

    const LRU lru;
    verificar_escolha(lru, estado, 2);

    estado.quadros[0].ultimo_acesso = 2;
    verificar_escolha(lru, estado, 2);
    estado.quadros[0].ordem_carregamento = 2;
    verificar_escolha(lru, estado, 0);
}

void testar_lru_apos_acerto() {
    constexpr std::array referencias{
        ReferenciaPagina{7}, ReferenciaPagina{0}, ReferenciaPagina{7}, ReferenciaPagina{4}
    };
    GerenciadorMemoria memoria(2, std::make_unique<LRU>());
    memoria.processar_referencia(referencias, 0);
    memoria.processar_referencia(referencias, 1);
    const auto acerto = memoria.processar_referencia(referencias, 2);
    verificar(acerto.acerto && memoria.estado().quadros[0].ultimo_acesso == 3,
              "O gerenciador deve atualizar o último acesso da página 7 no acerto.");

    const auto troca = memoria.processar_referencia(referencias, 3);
    verificar(troca.pagina_removida == 0 && troca.indice_quadro == 1,
              "O LRU deve remover a página 0 após o acerto na página 7.");
}
}

int main(int argc, char** argv) {
    try {
        verificar(argc == 2, "Informe o cenário de teste.");
        const std::string_view cenario{argv[1]};
        if (cenario == "fifo") {
            testar_fifo();
        } else if (cenario == "lru") {
            testar_lru();
        } else if (cenario == "lru_acerto") {
            testar_lru_apos_acerto();
        } else {
            throw std::runtime_error("Cenário desconhecido.");
        }
    } catch (const std::exception& erro) {
        std::cerr << erro.what() << '\n';
        return 1;
    }
    return 0;
}
