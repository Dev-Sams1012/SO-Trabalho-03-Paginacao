#pragma once

#include <ftxui/dom/elements.hpp>

struct ResultadoPasso;

// Um passo nulo representa a simulação antes da primeira referência.
ftxui::Element renderizar_destaques(const ResultadoPasso *passo);
ftxui::Decorator destaque_do_resultado(bool acerto);
