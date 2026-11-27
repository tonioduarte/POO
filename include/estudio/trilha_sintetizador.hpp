#ifndef ESTUDIO_TRILHA_SINTETIZADOR_HPP
#define ESTUDIO_TRILHA_SINTETIZADOR_HPP

#include "estudio/trilha_audio.hpp"
#include "estudio/sincronizavel_midi.hpp"
#include <string>

namespace estudio {

// R7: Classe concreta final
// R8: Herança múltipla pública da base abstrata (TrilhaAudio) e da interface pura (SincronizavelMidi)
class TrilhaSintetizador final : public TrilhaAudio, public SincronizavelMidi {
public:
    TrilhaSintetizador(std::string identificador, double ganhoDb, std::string tipoOnda,
                       int totalCompassos, int bpm, int canalMidi);
    ~TrilhaSintetizador() override = default;

    // Sobrescritas de TrilhaAudio (R7: override em todas)
    double calcularDuracaoSegundos() const override;
    std::string obterDescricaoTecnica() const override;

    // Sobrescritas do contrato SincronizavelMidi (R6, R8)
    void sincronizarBpm(int novoBpm) override;
    int obterBpm() const override;
    void definirCanalMidi(int canal) override;
    int obterCanalMidi() const override;

    const std::string& obterTipoOnda() const noexcept;

private:
    std::string tipoOnda_;
    int totalCompassos_;
    int bpm_;
    int canalMidi_;
};

} // namespace estudio

#endif // ESTUDIO_TRILHA_SINTETIZADOR_HPP
