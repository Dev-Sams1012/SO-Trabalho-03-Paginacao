#include "simulacao.hpp"

#include <stdexcept>
#include <utility>

Simulacao::Simulacao(std::size_t quantidade_quadros,
                     AlgoritmoSubstituicao algoritmo,
                     std::vector<ReferenciaPagina> referencias,
                     CriarEstrategia criar_estrategia)
    : referencias_(std::move(referencias)),
      gerenciador_(quantidade_quadros,
                   criar_estrategia
                       ? criar_estrategia(algoritmo)
                       : throw std::invalid_argument("Informe uma fábrica de estratégias.")),
      estado_inicial_(gerenciador_.estado()) {}

bool Simulacao::avancar() {
  const auto indice = passo_atual();
  if (indice == total_passos()) {
    return false;
  }

  // Registra o estado antes da execução para suportar voltar e falha atômica.
  auto &resultado = historico_.registrar_estado_anterior(estado());
  try {
    resultado = gerenciador_.processar_referencia(referencias_, indice);
  } catch (...) {
    // Restaura o snapshot salvo antes do passo, desfazendo alterações parciais.
    gerenciador_.restaurar_estado(*historico_.retirar_ultimo_passo());
    throw;
  }
  return true;
}

bool Simulacao::voltar() {
  auto anterior = historico_.retirar_ultimo_passo();
  if (!anterior) {
    return false;
  }

  gerenciador_.restaurar_estado(std::move(*anterior));
  return true;
}

void Simulacao::reiniciar() {
  gerenciador_.restaurar_estado(estado_inicial_);
  historico_.limpar();
}

ResultadoExecucao Simulacao::executar_tudo() {
  while (avancar()) {}
  return {estatisticas(), gerenciador_.conjunto_residente()};
}

const EstadoMemoria &Simulacao::estado() const { return gerenciador_.estado(); }

const EstatisticasPaginacao &Simulacao::estatisticas() const { return estado().estatisticas; }

std::size_t Simulacao::passo_atual() const { return estado().referencias_processadas; }

std::size_t Simulacao::total_passos() const { return referencias_.size(); }

const ReferenciaPagina *Simulacao::referencia_atual() const {
  const auto *resultado = ultimo_resultado();
  return resultado ? &resultado->referencia : nullptr;
}

const ResultadoPasso *Simulacao::ultimo_resultado() const { return historico_.ultimo_resultado(); }
