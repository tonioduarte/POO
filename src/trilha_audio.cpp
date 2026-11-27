#include "estudio/trilha_audio.hpp"
#include <utility>

namespace estudio {

TrilhaAudio::TrilhaAudio(std::string identificador)
    : identificador_(std::move(identificador)) {}

const std::string& TrilhaAudio::obterIdentificador() const noexcept {
    return identificador_;
}

std::string TrilhaAudio::gerarFichaTecnica() const {
    // Moldura fixa da base que invoca os métodos puramente virtuais (R11)
    std::string relatorio = "[Trilha: " + identificador_ + "] ";
    relatorio += "Duração estimada: " + std::to_string(calcularDuracaoSegundos()) + "s | ";
    relatorio += "Detalhes: " + obterDescricaoTecnica();
    return relatorio;
}

} // namespace estudio
