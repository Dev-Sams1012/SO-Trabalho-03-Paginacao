#pragma once

#include <cstddef>

#include "modelos/tipo_acesso.hpp"

struct ReferenciaPagina {
    std::size_t pagina{0};
    TipoAcesso acesso{TipoAcesso::leitura};
};
