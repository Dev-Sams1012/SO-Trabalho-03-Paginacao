#include "fabrica_algoritmos.hpp"

#include <stdexcept>

#include "clock.hpp"
#include "fifo.hpp"
#include "lfu.hpp"
#include "lru.hpp"
#include "mfu.hpp"
#include "nru.hpp"
#include "otimo.hpp"

std::unique_ptr<IEstrategiaSubstituicao> FabricaAlgoritmos::criar(AlgoritmoSubstituicao algoritmo) {
    switch (algoritmo) {
        case AlgoritmoSubstituicao::fifo:
            return std::make_unique<FIFO>();
        case AlgoritmoSubstituicao::lru:
            return std::make_unique<LRU>();
        case AlgoritmoSubstituicao::otimo:
            return std::make_unique<Otimo>();
        case AlgoritmoSubstituicao::clock:
            return std::make_unique<Clock>();
        case AlgoritmoSubstituicao::nru:
            return std::make_unique<NRU>();
        case AlgoritmoSubstituicao::lfu:
            return std::make_unique<LFU>();
        case AlgoritmoSubstituicao::mfu:
            return std::make_unique<MFU>();
    }

    throw std::invalid_argument("Algoritmo de substituição inválido.");
}
