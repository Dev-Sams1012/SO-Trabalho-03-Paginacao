#include "gerenciador_memoria.hpp"

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

namespace {
struct LocalizacaoQuadro {
  bool acerto;
  std::optional<std::size_t> indice;
};

LocalizacaoQuadro localizar_quadro(const std::vector<Quadro> &quadros,
                                   const std::optional<std::size_t> &pagina) {
  const auto encontrado = std::ranges::find(quadros, pagina, &Quadro::pagina);
  if (encontrado != quadros.end()) {
    return {true, static_cast<std::size_t>(encontrado - quadros.begin())};
  }

  const auto livre =
      std::ranges::find(quadros, std::optional<std::size_t>{}, &Quadro::pagina);
  if (livre != quadros.end()) {
    return {false, static_cast<std::size_t>(livre - quadros.begin())};
  }

  return {false, std::nullopt};
}

void contabilizar_referencia(EstadoMemoria &estado, const ResultadoPasso &resultado) {
  ++estado.estatisticas.total_referencias;
  estado.referencias_processadas = resultado.passo;
  if (!resultado.acerto) {
    ++estado.estatisticas.faltas_pagina;
  }
}

void contabilizar_eviccao(EstadoMemoria &estado, bool escrita_disco) {
  ++estado.estatisticas.eviccoes;
  estado.estatisticas.escritas_disco += escrita_disco;
}

std::size_t aplicar_escolha_vitima(EstadoMemoria &estado,
                                   IEstrategiaSubstituicao &estrategia,
                                   const ContextoSubstituicao &contexto,
                                   ResultadoPasso &resultado) {
  auto &quadros = estado.quadros;
  const auto &escolha = resultado.escolha_vitima.emplace(estrategia.escolher_vitima(contexto));

  for (const auto indice : escolha.quadros_para_zerar_r) {
    quadros.at(indice).bit_referencia = false;
  }
  if (escolha.novo_ponteiro_clock) {
    if (*escolha.novo_ponteiro_clock >= quadros.size()) {
      throw std::out_of_range("O ponteiro Clock está fora dos quadros.");
    }
    estado.ponteiro_clock = *escolha.novo_ponteiro_clock;
  }

  const auto &vitima = quadros.at(escolha.indice_vitima);
  resultado.pagina_removida = vitima.pagina;
  resultado.escrita_disco = vitima.bit_modificacao;
  contabilizar_eviccao(estado, resultado.escrita_disco);
  return escolha.indice_vitima;
}

void atualizar_quadro(EstadoMemoria &estado, ResultadoPasso &resultado) {
  auto &quadro = estado.quadros[resultado.indice_quadro];
  if (!resultado.acerto) {
    const auto pagina = std::optional{resultado.referencia.pagina};
    quadro = Quadro{.pagina = pagina, .ordem_carregamento = estado.proxima_ordem_carregamento++};
    resultado.pagina_carregada = pagina;
  }

  quadro.bit_referencia = true;
  quadro.bit_modificacao |= resultado.referencia.acesso == TipoAcesso::escrita;
  quadro.ultimo_acesso = resultado.passo;
  ++quadro.acessos_desde_carga;
}

void aplicar_ajustes_finais(EstadoMemoria &estado,
                            const IEstrategiaSubstituicao &estrategia,
                            const ContextoSubstituicao &contexto,
                            ResultadoPasso &resultado) {
  resultado.atualizacao_estrategia = estrategia.finalizar_referencia(contexto);
  for (const auto indice : resultado.atualizacao_estrategia.quadros_para_zerar_r) {
    estado.quadros.at(indice).bit_referencia = false;
  }
}
} // namespace

ResultadoPasso
GerenciadorMemoria::processar_referencia(std::span<const ReferenciaPagina> referencias,
                                         std::size_t indice_referencia) {
  if (indice_referencia >= referencias.size()) {
    throw std::out_of_range("O índice da referência está fora do trace.");
  }
  if (indice_referencia != estado_.referencias_processadas) {
    throw std::invalid_argument("O índice deve corresponder à próxima referência.");
  }

  ResultadoPasso resultado{};
  resultado.referencia = referencias[indice_referencia];
  resultado.passo = indice_referencia + 1;
  const auto pagina = std::optional{resultado.referencia.pagina};

  const auto localizacao = localizar_quadro(estado_.quadros, pagina);
  resultado.acerto = localizacao.acerto;
  contabilizar_referencia(estado_, resultado);

  // A estratégia vê também o passo corrente, inclusive ao decidir o reset do NRU.
  const ContextoSubstituicao contexto{estado_, referencias, indice_referencia};

  if (localizacao.indice) {
    resultado.indice_quadro = *localizacao.indice;
  } else {
    resultado.indice_quadro =
        aplicar_escolha_vitima(estado_, *estrategia_, contexto, resultado);
  }

  atualizar_quadro(estado_, resultado);
  // Ajustes posteriores ao acesso, como o reset periódico do bit R no NRU.
  aplicar_ajustes_finais(estado_, *estrategia_, contexto, resultado);
  return resultado;
}
