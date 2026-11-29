#include "argumentos_execucao.hpp"

#include <charconv>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {
AlgoritmoSubstituicao interpretar_algoritmo(std::string_view valor) {
  using enum AlgoritmoSubstituicao;
  constexpr std::pair<std::string_view, AlgoritmoSubstituicao> algoritmos[]{{"fifo", fifo},
                                                                            {"lru", lru},
                                                                            {"opt", otimo},
                                                                            {"clock", clock},
                                                                            {"nru", nru},
                                                                            {"lfu", lfu},
                                                                            {"mfu", mfu}};
  for (const auto &[nome, algoritmo] : algoritmos) {
    if (valor == nome) {
      return algoritmo;
    }
  }
  throw std::invalid_argument("Algoritmo inválido para --algo: " + std::string(valor));
}

std::string_view ler_valor(int &indice, int argc, const char *const *argv, std::string_view opcao) {
  if (indice + 1 >= argc) {
    throw std::invalid_argument("Informe um valor para " + std::string(opcao) + ".");
  }
  const std::string_view valor{argv[indice + 1]};
  // Não consome a próxima opção como se fosse o valor ausente.
  if (valor.empty() || valor.starts_with("--")) {
    throw std::invalid_argument("Informe um valor para " + std::string(opcao) + ".");
  }
  ++indice;
  return valor;
}

void verificar_repeticao(bool repetida, std::string_view opcao) {
  if (repetida) {
    throw std::invalid_argument("Opção repetida: " + std::string(opcao));
  }
}
} // namespace

ArgumentosExecucao interpretar_argumentos(int argc, const char *const *argv) {
  std::optional<AlgoritmoSubstituicao> algoritmo;
  std::size_t quantidade_quadros = 0;
  std::filesystem::path caminho_trace;
  bool verbose = false;

  for (int indice = 1; indice < argc; ++indice) {
    const std::string_view opcao{argv[indice]};
    if (opcao == "--algo") {
      verificar_repeticao(algoritmo.has_value(), opcao);
      algoritmo = interpretar_algoritmo(ler_valor(indice, argc, argv, opcao));
    } else if (opcao == "--frames") {
      verificar_repeticao(quantidade_quadros != 0, opcao);
      const auto valor = ler_valor(indice, argc, argv, opcao);
      const auto fim = valor.data() + valor.size();
      const auto [final, erro] = std::from_chars(valor.data(), fim, quantidade_quadros);
      if (erro != std::errc{} || final != fim || quantidade_quadros == 0) {
        throw std::invalid_argument("--frames deve ser um inteiro maior ou igual a 1.");
      }
    // A forma com '=' também aceita caminhos que começam com "--".
    } else if (opcao == "--trace" || opcao.starts_with("--trace=")) {
      verificar_repeticao(!caminho_trace.empty(), "--trace");
      const auto valor = opcao == "--trace" ? ler_valor(indice, argc, argv, opcao)
                                            : opcao.substr(std::string_view{"--trace="}.size());
      if (valor.empty()) {
        throw std::invalid_argument("Informe um valor para --trace.");
      }
      caminho_trace = valor;
    } else if (opcao == "--verbose") {
      verificar_repeticao(verbose, opcao);
      verbose = true;
    } else {
      throw std::invalid_argument("Opção desconhecida: " + std::string(opcao));
    }
  }

  if (!algoritmo) {
    throw std::invalid_argument("Opção obrigatória ausente: --algo.");
  }
  if (quantidade_quadros == 0) {
    throw std::invalid_argument("Opção obrigatória ausente: --frames.");
  }
  if (caminho_trace.empty()) {
    throw std::invalid_argument("Opção obrigatória ausente: --trace.");
  }
  return {*algoritmo, quantidade_quadros, std::move(caminho_trace), verbose};
}
