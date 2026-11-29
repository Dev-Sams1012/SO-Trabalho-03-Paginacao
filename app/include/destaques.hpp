#pragma once

#include <ftxui/dom/elements.hpp>

struct ResultadoPasso;

[[nodiscard]] ftxui::Element renderizar_destaques(const ResultadoPasso* passo);
[[nodiscard]] ftxui::Decorator destaque_do_resultado(bool acerto);
