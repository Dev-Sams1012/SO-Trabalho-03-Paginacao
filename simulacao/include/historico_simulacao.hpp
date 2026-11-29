#pragma once

#include <optional>
#include <vector>

#include "modelos/estado_memoria.hpp"
#include "resultados/resultado_passo.hpp"

class HistoricoSimulacao {
public:
    // Guarda o estado antes do passo e retorna o espaço para seu resultado.
    ResultadoPasso& registrar_estado_anterior(const EstadoMemoria& estado);
    [[nodiscard]] std::optional<EstadoMemoria> retirar_ultimo_passo();
    [[nodiscard]] const ResultadoPasso* ultimo_resultado() const;
    void limpar();

private:
    struct Passo {
        EstadoMemoria estado_anterior;
        ResultadoPasso resultado;
    };

    std::vector<Passo> passos_;
};
