#pragma once

#include <ftxui/dom/elements.hpp>

struct EstadoMemoria;
struct ResultadoPasso;

// O resultado, quando presente, destaca o quadro afetado pelo último passo.
ftxui::Element renderizar_frames(const EstadoMemoria &estado, const ResultadoPasso *passo);
