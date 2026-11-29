#pragma once

#include <ftxui/dom/elements.hpp>

struct EstatisticasPaginacao;

[[nodiscard]] ftxui::Element renderizar_estatisticas(const EstatisticasPaginacao& estatisticas);
