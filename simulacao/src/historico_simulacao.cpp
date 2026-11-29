#include "historico_simulacao.hpp"

#include <utility>

ResultadoPasso& HistoricoSimulacao::registrar_estado_anterior(const EstadoMemoria& estado) {
    passos_.push_back({estado, {}});
    return passos_.back().resultado;
}

std::optional<EstadoMemoria> HistoricoSimulacao::retirar_ultimo_passo() {
    if (passos_.empty()) {
        return std::nullopt;
    }

    auto estado = std::move(passos_.back().estado_anterior);
    passos_.pop_back();
    return estado;
}

const ResultadoPasso* HistoricoSimulacao::ultimo_resultado() const {
    return passos_.empty() ? nullptr : &passos_.back().resultado;
}

void HistoricoSimulacao::limpar() {
    passos_.clear();
}
