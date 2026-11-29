#pragma once

#include <cstddef>
#include <filesystem>

#include "modelos/algoritmo_substituicao.hpp"

struct ArgumentosExecucao {
    AlgoritmoSubstituicao algoritmo;
    std::size_t quantidade_quadros;
    std::filesystem::path caminho_trace;
    bool verbose;
};

// Ignora argv[0]. Argumentos inválidos geram std::invalid_argument.
[[nodiscard]] ArgumentosExecucao interpretar_argumentos(int argc, const char* const* argv);
