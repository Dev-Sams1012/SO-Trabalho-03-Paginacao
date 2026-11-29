#include "leitor_trace.hpp"

#include <charconv>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {
std::runtime_error
erro_sintaxe(const std::filesystem::path &caminho, std::size_t linha, std::string_view mensagem) {
  return std::runtime_error(caminho.string() + ":" + std::to_string(linha) + ": " +
                            std::string(mensagem));
}
} // namespace

std::vector<ReferenciaPagina> ler_trace(const std::filesystem::path &caminho) {
  std::ifstream arquivo(caminho);
  if (!arquivo.is_open()) {
    throw std::runtime_error("Não foi possível abrir o trace: " + caminho.string());
  }

  std::vector<ReferenciaPagina> referencias;
  std::string linha;
  std::size_t numero_linha = 0;
  while (std::getline(arquivo, linha)) {
    ++numero_linha;
    std::istringstream campos(linha);
    std::string pagina;
    // Linhas vazias e comentários podem ter espaços iniciais.
    if (!(campos >> pagina) || pagina.starts_with('#')) {
      continue;
    }

    ReferenciaPagina referencia{};
    const auto fim = pagina.data() + pagina.size();
    const auto [final, erro] = std::from_chars(pagina.data(), fim, referencia.pagina);
    if (erro != std::errc{} || final != fim) {
      throw erro_sintaxe(caminho, numero_linha, "Número de página inválido.");
    }

    // Sem o segundo campo, ReferenciaPagina mantém o acesso padrão de leitura.
    std::string acesso;
    if (campos >> acesso) {
      if (acesso == "W") {
        referencia.acesso = TipoAcesso::escrita;
      } else if (acesso != "R") {
        throw erro_sintaxe(caminho, numero_linha, "Tipo de acesso inválido. Use R ou W.");
      }
      std::string extra;
      // Cada linha aceita no máximo página e tipo de acesso.
      if (campos >> extra) {
        throw erro_sintaxe(caminho, numero_linha, "Campos extras após o tipo de acesso.");
      }
    }
    referencias.push_back(referencia);
  }

  // EOF é esperado; outras falhas do stream indicam leitura incompleta.
  if (arquivo.bad() || !arquivo.eof()) {
    throw std::runtime_error("Falha ao ler o trace: " + caminho.string());
  }
  return referencias;
}
