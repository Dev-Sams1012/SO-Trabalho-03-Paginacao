#pragma once

#include <filesystem>
#include <vector>

#include "modelos/referencia_pagina.hpp"

// Erros de sintaxe, abertura ou leitura geram std::runtime_error.
std::vector<ReferenciaPagina> ler_trace(const std::filesystem::path &caminho);
