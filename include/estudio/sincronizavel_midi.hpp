#ifndef ESTUDIO_SINCRONIZAVEL_MIDI_HPP
#define ESTUDIO_SINCRONIZAVEL_MIDI_HPP

namespace estudio {

// R6: Interface pura representando um contrato operacional do estúdio musical.
// Define a capacidade de sincronização com o relógio MIDI e barramento de controle.
// Não contém nenhum dado membro.
class SincronizavelMidi {
public:
    virtual ~SincronizavelMidi() = default;

    virtual void sincronizarBpm(int novoBpm) = 0;
    virtual int obterBpm() const = 0;
    virtual void definirCanalMidi(int canal) = 0;
    virtual int obterCanalMidi() const = 0;
};

} // namespace estudio

#endif // ESTUDIO_SINCRONIZAVEL_MIDI_HPP
