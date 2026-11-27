#include "estudio/trilha_sintetizador.hpp"
#include <utility>

namespace estudio {

TrilhaSintetizador::TrilhaSintetizador(std::string identificador, double ganhoDb, std::string tipoOnda,
                                       int totalCompassos, int bpm, int canalMidi)
    : TrilhaAudio(std::move(identificador), ganhoDb),
      tipoOnda_(std::move(tipoOnda)),
      totalCompassos_(totalCompassos),
      bpm_(bpm),
      canalMidi_(canalMidi) {}

double TrilhaSintetizador::calcularDuracaoSegundos() const {
    if (bpm_ <= 0) {
        return 0.0;
    }
    // Cada compasso 4/4 tem 4 batidas. Duração em segundos = compassos * (4 * 60 / bpm)
    return static_cast<double>(totalCompassos_) * (240.0 / static_cast<double>(bpm_));
}

std::string TrilhaSintetizador::obterDescricaoTecnica() const {
    return "Sintetizador digital [" + tipoOnda_ + "] sincronizado em " +
           std::to_string(bpm_) + " BPM no canal MIDI " + std::to_string(canalMidi_);
}

void TrilhaSintetizador::sincronizarBpm(int novoBpm) {
    if (novoBpm > 0) {
        bpm_ = novoBpm;
    }
}

int TrilhaSintetizador::obterBpm() const {
    return bpm_;
}

void TrilhaSintetizador::definirCanalMidi(int canal) {
    canalMidi_ = canal;
}

int TrilhaSintetizador::obterCanalMidi() const {
    return canalMidi_;
}

const std::string& TrilhaSintetizador::obterTipoOnda() const noexcept {
    return tipoOnda_;
}

} // namespace estudio
