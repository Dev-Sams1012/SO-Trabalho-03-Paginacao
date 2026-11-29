#include "gerenciador_memoria.hpp"

#include <stdexcept>
#include <utility>

GerenciadorMemoria::GerenciadorMemoria(std::size_t quantidade_quadros,
                                       std::unique_ptr<IEstrategiaSubstituicao> estrategia)
    : estrategia_(std::move(estrategia)) {
  if (quantidade_quadros == 0 || !estrategia_) {
    throw std::invalid_argument("Informe pelo menos um quadro e uma estratégia válida.");
  }

  estado_.quadros.resize(quantidade_quadros);
}

const EstadoMemoria &GerenciadorMemoria::estado() const { return estado_; }

void GerenciadorMemoria::restaurar_estado(EstadoMemoria estado) {
  // Um snapshot de outra configuração não pode ser aplicado a este gerenciador.
  if (estado.quadros.size() != estado_.quadros.size()) {
    throw std::invalid_argument("O snapshot possui uma quantidade de quadros diferente.");
  }

  estado_ = std::move(estado);
}

std::vector<std::optional<std::size_t>> GerenciadorMemoria::conjunto_residente() const {
  std::vector<std::optional<std::size_t>> paginas;
  paginas.reserve(estado_.quadros.size());

  for (const auto &quadro : estado_.quadros) {
    paginas.push_back(quadro.pagina);
  }

  return paginas;
}
