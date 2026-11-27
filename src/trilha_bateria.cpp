#include "estudio/trilha_bateria.hpp"
#include <utility>

namespace estudio {

TrilhaBateria::TrilhaBateria(std::string identificador, double ganhoDb, int quantidadePecas, double duracaoSegundos)
    : TrilhaAudio(std::move(identificador), ganhoDb),
      quantidadePecas_(quantidadePecas),
      duracaoSegundos_(duracaoSegundos) {}

double TrilhaBateria::calcularDuracaoSegundos() const {
    return duracaoSegundos_;
}

std::string TrilhaBateria::obterDescricaoTecnica() const {
    return "Kit de bateria acustica com " + std::to_string(quantidadePecas_) + " pecas microfonadas";
}

int TrilhaBateria::obterQuantidadePecas() const noexcept {
    return quantidadePecas_;
}

} // namespace estudio
