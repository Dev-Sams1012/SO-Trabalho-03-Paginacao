#pragma once

#include <ftxui/dom/elements.hpp>

class Simulacao;

// Os controles são desenhados pelo chamador, que também trata os eventos.
[[nodiscard]] ftxui::Element renderizar_tela_principal(const Simulacao& simulacao,
                                                       ftxui::Element controles);
