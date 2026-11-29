#pragma once

#include <cstddef>
#include <optional>

struct Quadro {
  // Um quadro sem página está livre. O identificador 0 é válido.
  std::optional<std::size_t> pagina;
  bool bit_referencia{false};         // Ativado a cada acesso.
  bool bit_modificacao{false};        // Ativado em escritas e preservado até a evicção.
  std::size_t ordem_carregamento{0};  // Sequência de carregamentos a partir de 1.
  std::size_t ultimo_acesso{0};       // Passo a partir de 1, atualizado também nos acertos.
  std::size_t acessos_desde_carga{0}; // A carga conta como o primeiro acesso.
};
