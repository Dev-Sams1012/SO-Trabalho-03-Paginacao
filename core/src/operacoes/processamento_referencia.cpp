#include "gerenciador_memoria.hpp"

#include <algorithm>
#include <stdexcept>

ResultadoPasso
GerenciadorMemoria::processar_referencia(std::span<const ReferenciaPagina> referencias,
                                         std::size_t indice_referencia) {
  if (indice_referencia >= referencias.size()) {
    throw std::out_of_range("O índice da referência está fora do trace.");
  }
  if (indice_referencia != estado_.referencias_processadas) {
    throw std::invalid_argument("O índice deve corresponder à próxima referência.");
  }

  auto &quadros = estado_.quadros;
  auto &estatisticas = estado_.estatisticas;

  ResultadoPasso resultado{};
  resultado.referencia = referencias[indice_referencia];
  resultado.passo = indice_referencia + 1;
  ++estatisticas.total_referencias;
  estado_.referencias_processadas = resultado.passo;

  // A estratégia vê também o passo corrente, inclusive ao decidir o reset do NRU.
  const ContextoSubstituicao contexto{estado_, referencias, indice_referencia};
  const auto pagina = std::optional{resultado.referencia.pagina};

  // Procura a página; em uma falta, procura o quadro livre de menor índice.
  auto encontrado = std::ranges::find(quadros, pagina, &Quadro::pagina);
  resultado.acerto = encontrado != quadros.end();
  if (!resultado.acerto) {
    ++estatisticas.faltas_pagina;
    encontrado = std::ranges::find(quadros, std::optional<std::size_t>{}, &Quadro::pagina);
  }

  if (encontrado != quadros.end()) {
    resultado.indice_quadro = static_cast<std::size_t>(encontrado - quadros.begin());
  } else {
    // Falta com todos os quadros ocupados: a estratégia decide e o gerenciador aplica.
    const auto &escolha = resultado.escolha_vitima.emplace(estrategia_->escolher_vitima(contexto));
    for (const auto indice : escolha.quadros_para_zerar_r) {
      quadros.at(indice).bit_referencia = false;
    }
    if (escolha.novo_ponteiro_clock) {
      if (*escolha.novo_ponteiro_clock >= quadros.size()) {
        throw std::out_of_range("O ponteiro Clock está fora dos quadros.");
      }
      estado_.ponteiro_clock = *escolha.novo_ponteiro_clock;
    }

    const auto &vitima = quadros.at(escolha.indice_vitima);
    resultado.indice_quadro = escolha.indice_vitima;
    resultado.pagina_removida = vitima.pagina;
    resultado.escrita_disco = vitima.bit_modificacao;
    ++estatisticas.eviccoes;
    estatisticas.escritas_disco += resultado.escrita_disco;
  }

  auto &quadro = quadros[resultado.indice_quadro];
  if (!resultado.acerto) {
    quadro = Quadro{.pagina = pagina, .ordem_carregamento = estado_.proxima_ordem_carregamento++};
    resultado.pagina_carregada = pagina;
  }
  quadro.bit_referencia = true;
  quadro.bit_modificacao |= resultado.referencia.acesso == TipoAcesso::escrita;
  quadro.ultimo_acesso = resultado.passo;
  ++quadro.acessos_desde_carga;

  // Ajustes posteriores ao acesso, como o reset periódico do bit R no NRU.
  resultado.atualizacao_estrategia = estrategia_->finalizar_referencia(contexto);
  for (const auto indice : resultado.atualizacao_estrategia.quadros_para_zerar_r) {
    quadros.at(indice).bit_referencia = false;
  }

  return resultado;
}
