#include "estudio/trilha_voz.hpp"
#include <utility>

namespace estudio {

TrilhaVoz::TrilhaVoz(std::string identificador, double ganhoDb, std::string vocalista, double duracaoSegundos)
    : TrilhaAudio(std::move(identificador), ganhoDb),
      vocalista_(std::move(vocalista)),
      duracaoSegundos_(duracaoSegundos) {}

double TrilhaVoz::calcularDuracaoSegundos() const {
    return duracaoSegundos_;
}

std::string TrilhaVoz::obterDescricaoTecnica() const {
    return "Gravacao vocal solo pelo interprete: " + vocalista_;
}

const std::string& TrilhaVoz::obterVocalista() const noexcept {
    return vocalista_;
}

}
