#ifndef ESTUDIO_TRILHA_AUDIO_HPP
#define ESTUDIO_TRILHA_AUDIO_HPP

#include <string>

namespace estudio {

class TrilhaAudio {
public:
    virtual ~TrilhaAudio() = default;

    // Base polimórfica não se copia por valor
    TrilhaAudio(const TrilhaAudio&) = delete;
    TrilhaAudio& operator=(const TrilhaAudio&) = delete;

    TrilhaAudio(TrilhaAudio&&) noexcept = default;
    TrilhaAudio& operator=(TrilhaAudio&&) noexcept = default;

    virtual double calcularDuracaoSegundos() const = 0;
    virtual std::string obterDescricaoTecnica() const = 0;

    // R11: Método não-virtual que chama as puras (Template Method / moldura)
    std::string gerarFichaTecnica() const;

protected:
    explicit TrilhaAudio(std::string identificador);

    const std::string& obterIdentificador() const noexcept;

private:
    std::string identificador_;
};

} // namespace estudio

#endif // ESTUDIO_TRILHA_AUDIO_HPP
