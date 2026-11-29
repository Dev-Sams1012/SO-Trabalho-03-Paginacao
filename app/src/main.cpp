#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/node.hpp>

#include "argumentos_execucao.hpp"
#include "fabrica_algoritmos.hpp"
#include "leitor_trace.hpp"
#include "simulacao.hpp"
#include "tela_principal.hpp"

namespace {
std::string_view nome_algoritmo(AlgoritmoSubstituicao algoritmo) {
  switch (algoritmo) {
  case AlgoritmoSubstituicao::fifo:
    return "FIFO";
  case AlgoritmoSubstituicao::lru:
    return "LRU";
  case AlgoritmoSubstituicao::otimo:
    return "Ótimo";
  case AlgoritmoSubstituicao::clock:
    return "Clock";
  case AlgoritmoSubstituicao::nru:
    return "NRU";
  case AlgoritmoSubstituicao::lfu:
    return "LFU";
  case AlgoritmoSubstituicao::mfu:
    return "MFU";
  }
  return {};
}

void executar_interface(Simulacao &simulacao, const ArgumentosExecucao &argumentos) {
  using namespace ftxui;
  auto tela = ScreenInteractive::Fullscreen();
  Element conteudo_renderizado;
  Box area_visivel{};
  // A linha focada persiste entre redesenhos para preservar a posição da rolagem.
  int linha_foco = 0;
  const auto avancar = [&simulacao] { simulacao.avancar(); };
  const auto voltar = [&simulacao] { simulacao.voltar(); };
  const auto executar_tudo = [&simulacao] { simulacao.executar_tudo(); };
  const auto reiniciar = [&simulacao] { simulacao.reiniciar(); };

  auto botoes = Container::Horizontal({Button("Avançar [a]", avancar),
                                       Button("Voltar [v]", voltar),
                                       Button("Executar tudo [t]", executar_tudo),
                                       Button("Reiniciar [r]", reiniciar)});

  auto interface = Renderer(botoes, [&] {
    Elements elementos_botoes;
    for (std::size_t indice = 0; indice < botoes->ChildCount(); ++indice) {
      elementos_botoes.push_back(botoes->ChildAt(indice)->Render());
    }

    const auto *referencia = simulacao.referencia_atual();
    std::string referencia_atual = "Referência: —";
    if (referencia) {
      referencia_atual = "Referência: " + std::to_string(referencia->pagina) +
                         (referencia->acesso == TipoAcesso::escrita ? " (W)" : " (R)");
    }

    conteudo_renderizado = renderizar_tela_principal(
        simulacao,
        vbox({text("Algoritmo: " + std::string(nome_algoritmo(argumentos.algoritmo)) +
                   "   Frames: " + std::to_string(argumentos.quantidade_quadros)),
              paragraph("Trace: " + argumentos.caminho_trace.string()),
              text("Progresso: " + std::to_string(simulacao.passo_atual()) + "/" +
                   std::to_string(simulacao.total_passos()) + "   " + referencia_atual),
              flexbox(std::move(elementos_botoes), FlexboxConfig().SetGap(1, 0))}));

    return vbox({conteudo_renderizado | focusPosition(0, linha_foco) | vscroll_indicator | yframe |
                     reflect(area_visivel) | flex,
                 text("PgUp/PgDn: rolar   q: sair") | dim});
  });

  auto eventos = CatchEvent(interface, [&](Event evento) {
    if (evento == Event::Character('a')) {
      avancar();
    } else if (evento == Event::Character('v')) {
      voltar();
    } else if (evento == Event::Character('t')) {
      executar_tudo();
    } else if (evento == Event::Character('r')) {
      reiniciar();
    } else if (evento == Event::PageUp || evento == Event::PageDown) {
      const int altura_visivel = area_visivel.y_max - area_visivel.y_min + 1;
      const int ultima_linha = conteudo_renderizado->requirement().min_y - 1;
      // Desloca metade da área visível e limita o foco às linhas existentes.
      const int deslocamento = std::max(1, altura_visivel / 2);
      const int direcao = evento == Event::PageDown ? 1 : -1;
      linha_foco = std::clamp(linha_foco + direcao * deslocamento, 0, std::max(0, ultima_linha));
    } else if (evento == Event::Character('q')) {
      tela.Exit();
    } else {
      return false;
    }
    return true;
  });

  tela.Loop(eventos);
}
} // namespace

int main(int argc, char **argv) {
  try {
    const auto argumentos = interpretar_argumentos(argc, argv);
    Simulacao simulacao(argumentos.quantidade_quadros,
                        argumentos.algoritmo,
                        ler_trace(argumentos.caminho_trace),
                        FabricaAlgoritmos::criar);
    executar_interface(simulacao, argumentos);
  } catch (const std::exception &erro) {
    std::cerr << "Erro: " << erro.what() << '\n';
    return 1;
  }
  return 0;
}
