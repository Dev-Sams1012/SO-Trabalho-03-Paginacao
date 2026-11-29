#include <algorithm>
#include <exception>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>

#include "argumentos_execucao.hpp"
#include "fabrica_algoritmos.hpp"
#include "leitor_trace.hpp"
#include "simulacao.hpp"

namespace {
std::string_view nome_algoritmo(AlgoritmoSubstituicao algoritmo) {
  switch (algoritmo) {
  case AlgoritmoSubstituicao::fifo:
    return "FIFO";
  case AlgoritmoSubstituicao::lru:
    return "LRU";
  case AlgoritmoSubstituicao::otimo:
    return "Ótimo";
  case AlgoritmoSubstituicao::clock:
    return "Clock";
  case AlgoritmoSubstituicao::nru:
    return "NRU";
  case AlgoritmoSubstituicao::lfu:
    return "LFU";
  case AlgoritmoSubstituicao::mfu:
    return "MFU";
  }
  return {};
}

std::string formatar_pagina(const std::optional<std::size_t> &pagina) {
  return pagina ? std::to_string(*pagina) : ".";
}

void imprimir_passo(const ResultadoPasso &passo, const EstadoMemoria &estado) {
  std::cout << passo.passo << " ref=" << passo.referencia.pagina << " [";
  for (std::size_t indice = 0; indice < estado.quadros.size(); ++indice) {
    if (indice > 0) {
      std::cout << ' ';
    }
    std::cout << formatar_pagina(estado.quadros[indice].pagina);
  }
  std::cout << "] " << (passo.acerto ? "acerto" : "falta");
  if (passo.pagina_removida) {
    std::cout << " (remove " << *passo.pagina_removida;
    if (passo.escrita_disco) {
      std::cout << ", escrita em disco";
    }
    std::cout << ')';
  }
  std::cout << '\n';
}

void imprimir_resumo(AlgoritmoSubstituicao algoritmo, const ResultadoExecucao &resultado) {
  const auto &estatisticas = resultado.estatisticas;
  std::cout << "Algoritmo: " << nome_algoritmo(algoritmo) << '\n'
            << "Frames: " << resultado.conjunto_residente.size() << '\n'
            << "Referências: " << estatisticas.total_referencias << '\n'
            << "Faltas de página: " << estatisticas.faltas_pagina << '\n'
            << "Taxa de faltas: " << std::fixed << std::setprecision(2)
            << estatisticas.taxa_faltas() << "%\n"
            << "Evicções: " << estatisticas.eviccoes << '\n'
            << "Escritas em disco: " << estatisticas.escritas_disco << '\n'
            << "Conjunto residente final:\n";

  std::ostringstream indices;
  std::ostringstream paginas;
  indices << "frame_ids:";
  paginas << "page_ids: ";
  for (std::size_t indice = 0; indice < resultado.conjunto_residente.size(); ++indice) {
    const auto quadro = std::to_string(indice);
    const auto pagina = formatar_pagina(resultado.conjunto_residente[indice]);
    // Alinha os índices e valores mesmo quando seus comprimentos diferem.
    const auto largura = static_cast<int>(std::max(quadro.size(), pagina.size()));
    indices << "   " << std::setw(largura) << quadro;
    paginas << "   " << std::setw(largura) << pagina;
  }
  std::cout << indices.str() << '\n' << paginas.str() << '\n';
}
} // namespace

int main(int argc, char **argv) {
  try {
    // A entrada é convertida em dados tipados antes de montar a simulação comum.
    const auto argumentos = interpretar_argumentos(argc, argv);
    Simulacao simulacao(argumentos.quantidade_quadros,
                        argumentos.algoritmo,
                        ler_trace(argumentos.caminho_trace),
                        FabricaAlgoritmos::criar);
    if (argumentos.verbose) {
      while (simulacao.avancar()) {
        imprimir_passo(*simulacao.ultimo_resultado(), simulacao.estado());
      }
    }
    imprimir_resumo(argumentos.algoritmo, simulacao.executar_tudo());
  } catch (const std::exception &erro) {
    std::cerr << "Erro: " << erro.what() << '\n';
    return 1;
  }
  return 0;
}
