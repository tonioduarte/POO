#include "estudio/trilha_voz.hpp"
#include <utility>

namespace estudio {

int TrilhaVoz::criados_ = 0;
int TrilhaVoz::vivos_ = 0;

TrilhaVoz::TrilhaVoz(std::string identificador, double ganhoDb, std::string vocalista, double duracaoSegundos)
    : TrilhaAudio(std::move(identificador), ganhoDb),
      vocalista_(std::move(vocalista)),
      duracaoSegundos_(duracaoSegundos) {
    ++criados_;
    ++vivos_;
}

TrilhaVoz::~TrilhaVoz() {
    --vivos_;
}

double TrilhaVoz::calcularDuracaoSegundos() const {
    return duracaoSegundos_;
}

std::string TrilhaVoz::obterDescricaoTecnica() const {
    return "Gravacao vocal solo pelo intérprete: " + vocalista_;
}

const std::string& TrilhaVoz::obterVocalista() const noexcept {
    return vocalista_;
}

int TrilhaVoz::obterCriados() noexcept {
    return criados_;
}

int TrilhaVoz::obterVivos() noexcept {
    return vivos_;
}

} // namespace estudio
