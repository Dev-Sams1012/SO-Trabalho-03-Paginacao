#pragma once

#include <ftxui/dom/elements.hpp>

struct EstadoMemoria;
struct ResultadoPasso;

ftxui::Element renderizar_frames(const EstadoMemoria &estado, const ResultadoPasso *passo);
