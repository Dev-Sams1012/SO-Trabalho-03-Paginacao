#include "tela_principal.hpp"

#include <utility>

#include "destaques.hpp"
#include "painel_estatisticas.hpp"
#include "simulacao.hpp"
#include "visualizacao_frames.hpp"

ftxui::Element renderizar_tela_principal(const Simulacao &simulacao, ftxui::Element controles) {
  using namespace ftxui;
  const auto *passo = simulacao.ultimo_resultado();
  return vbox({text("Simulador de Substituição de Páginas") | bold,
               separator(),
               renderizar_destaques(passo),
               renderizar_frames(simulacao.estado(), passo),
               renderizar_estatisticas(simulacao.estatisticas()),
               separator(),
               std::move(controles)});
}
