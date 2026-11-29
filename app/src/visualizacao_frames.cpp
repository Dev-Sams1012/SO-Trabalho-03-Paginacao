#include "visualizacao_frames.hpp"

#include <string>
#include <utility>

#include "destaques.hpp"
#include "modelos/estado_memoria.hpp"
#include "resultados/resultado_passo.hpp"

ftxui::Element renderizar_frames(const EstadoMemoria& estado, const ResultadoPasso* passo) {
    using namespace ftxui;
    Elements quadros;
    quadros.reserve(estado.quadros.size());

    for (std::size_t indice = 0; indice < estado.quadros.size(); ++indice) {
        const auto& quadro = estado.quadros[indice];
        const auto pagina = quadro.pagina ? std::to_string(*quadro.pagina) : ".";
        const std::string bits = std::string("R=") + (quadro.bit_referencia ? "1" : "0") +
                                 "  M=" + (quadro.bit_modificacao ? "1" : "0");
        auto cartao = vbox({
            text("Frame " + std::to_string(indice)) | bold,
            text(quadro.pagina ? "Página " + pagina : ". (vazio)"),
            text(bits) | dim
        }) | border;

        if (passo && passo->indice_quadro == indice) {
            cartao = cartao | destaque_do_resultado(passo->acerto);
        }
        quadros.push_back(std::move(cartao));
    }

    return flexbox(std::move(quadros));
}
