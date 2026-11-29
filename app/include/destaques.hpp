#pragma once

#include <ftxui/dom/elements.hpp>

struct ResultadoPasso;

ftxui::Element renderizar_destaques(const ResultadoPasso *passo);
ftxui::Decorator destaque_do_resultado(bool acerto);
