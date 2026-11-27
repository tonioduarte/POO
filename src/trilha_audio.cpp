#include "estudio/trilha_audio.hpp"
#include <utility>

namespace estudio {

TrilhaAudio::TrilhaAudio(std::string identificador, double ganhoDb)
    : identificador_(std::move(identificador)), ganhoDb_(ganhoDb) {}

const std::string& TrilhaAudio::obterIdentificador() const noexcept {
    return identificador_;
}

double TrilhaAudio::obterGanhoDb() const noexcept {
    return ganhoDb_;
}

void TrilhaAudio::definirGanhoDb(double novoGanho) noexcept {
    ganhoDb_ = novoGanho;
}

std::string TrilhaAudio::gerarFichaTecnica() const {
    // R11: Moldura da base que invoca as operações puramente virtuais
    std::string relatorio = "[Trilha: " + identificador_ + " | Ganho: " + std::to_string(ganhoDb_) + " dB]\n";
    relatorio += "  -> Duracao Efetiva: " + std::to_string(calcularDuracaoSegundos()) + " s\n";
    relatorio += "  -> Detalhes: " + obterDescricaoTecnica();
    return relatorio;
}

} // namespace estudio
