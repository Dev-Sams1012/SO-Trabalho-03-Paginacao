#pragma once

#include <cstddef>

#include "modelos/tipo_acesso.hpp"

// A página 0 é válida; quando o trace omite o tipo de acesso, usa-se leitura.
struct ReferenciaPagina {
  std::size_t pagina{0};
  TipoAcesso acesso{TipoAcesso::leitura};
};
