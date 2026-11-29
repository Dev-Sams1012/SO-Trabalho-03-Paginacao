#include "destaques.hpp"

#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "resultados/resultado_passo.hpp"

namespace {
ftxui::Element listar_quadros(std::string_view rotulo, const std::vector<std::size_t>& quadros) {
    std::ostringstream linha;
    linha << rotulo;
    for (const auto quadro : quadros) {
        linha << ' ' << quadro;
    }
    return ftxui::paragraph(linha.str());
}
}

ftxui::Decorator destaque_do_resultado(bool acerto) {
    return ftxui::color(acerto ? ftxui::Color::GreenLight : ftxui::Color::YellowLight);
}

ftxui::Element renderizar_destaques(const ResultadoPasso* passo) {
    using namespace ftxui;
    if (!passo) {
        return text("Nenhuma referência processada.") | dim;
    }

    Elements detalhes;
    detalhes.push_back(text(passo->acerto ? "Acerto" : "Falta") |
                       bold | destaque_do_resultado(passo->acerto));

    if (passo->pagina_carregada) {
        detalhes.push_back(text("Página carregada: " + std::to_string(*passo->pagina_carregada)));
    }
    if (passo->pagina_removida) {
        detalhes.push_back(text("Vítima removida: " + std::to_string(*passo->pagina_removida)));
    }
    if (passo->escrita_disco) {
        detalhes.push_back(text("Escrita em disco") | color(Color::RedLight));
    }

    if (passo->escolha_vitima) {
        const auto& escolha = *passo->escolha_vitima;
        detalhes.push_back(listar_quadros("Frames examinados:", escolha.quadros_examinados));
        if (!escolha.quadros_para_zerar_r.empty()) {
            detalhes.push_back(listar_quadros("Bits R zerados na escolha:",
                                              escolha.quadros_para_zerar_r));
        }
        if (escolha.novo_ponteiro_clock) {
            detalhes.push_back(text("Novo ponteiro Clock: " +
                                    std::to_string(*escolha.novo_ponteiro_clock)));
        }
        if (escolha.classe_nru_vitima) {
            detalhes.push_back(text("Classe NRU da vítima: " +
                                    std::to_string(*escolha.classe_nru_vitima)));
        }
        if (escolha.frequencia_vitima) {
            detalhes.push_back(text("Frequência da vítima: " +
                                    std::to_string(*escolha.frequencia_vitima)));
        }
    }

    const auto& ajustes = passo->atualizacao_estrategia.quadros_para_zerar_r;
    if (!ajustes.empty()) {
        detalhes.push_back(listar_quadros("Bits R zerados após a referência:", ajustes));
    }

    return vbox(std::move(detalhes));
}
