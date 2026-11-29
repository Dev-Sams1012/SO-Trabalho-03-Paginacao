#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "gerenciador_memoria.hpp"
#include "historico_simulacao.hpp"
#include "modelos/algoritmo_substituicao.hpp"
#include "resultado_execucao.hpp"

class Simulacao {
public:
  using CriarEstrategia = std::unique_ptr<IEstrategiaSubstituicao> (*)(AlgoritmoSubstituicao);

  // Recebe a fábrica para não depender de implementações concretas de algoritmos.
  Simulacao(std::size_t quantidade_quadros,
            AlgoritmoSubstituicao algoritmo,
            std::vector<ReferenciaPagina> referencias,
            CriarEstrategia criar_estrategia);

  bool avancar();
  bool voltar();
  void reiniciar();
  // Avança até o fim e retorna as métricas e o conjunto residente final.
  ResultadoExecucao executar_tudo();

  const EstadoMemoria &estado() const;
  const EstatisticasPaginacao &estatisticas() const;
  std::size_t passo_atual() const;
  std::size_t total_passos() const;

  // As consultas apontam para o último passo executado, ou nullptr no passo
  // zero. Os ponteiros são válidos até a próxima operação de navegação.
  const ReferenciaPagina *referencia_atual() const;
  const ResultadoPasso *ultimo_resultado() const;

private:
  std::vector<ReferenciaPagina> referencias_;
  GerenciadorMemoria gerenciador_;
  EstadoMemoria estado_inicial_; // Base para reiniciar a navegação.
  HistoricoSimulacao historico_;
};
