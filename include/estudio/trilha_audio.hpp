#ifndef ESTUDIO_TRILHA_AUDIO_HPP
#define ESTUDIO_TRILHA_AUDIO_HPP

#include <string>

namespace estudio {

// R5: Classe base abstrata para qualquer trilha de áudio em um estúdio musical
class TrilhaAudio {
public:
    virtual ~TrilhaAudio() = default;

    // R5: Construtor de cópia e operador de atribuição desabilitados (base polimórfica)
    TrilhaAudio(const TrilhaAudio&) = delete;
    TrilhaAudio& operator=(const TrilhaAudio&) = delete;

    TrilhaAudio(TrilhaAudio&&) noexcept = default;
    TrilhaAudio& operator=(TrilhaAudio&&) noexcept = default;

    // R5: Pelo menos duas funções puramente virtuais especializadas por cada tipo de mídia
    virtual double calcularDuracaoSegundos() const = 0;
    virtual std::string obterDescricaoTecnica() const = 0;

    // R11: Método não-virtual que chama as funções puras (moldura / Template Method)
    std::string gerarFichaTecnica() const;

    // Consulta de atributos de domínio
    const std::string& obterIdentificador() const noexcept;
    double obterGanhoDb() const noexcept;

protected:
    TrilhaAudio(std::string identificador, double ganhoDb);

    void definirGanhoDb(double novoGanho) noexcept;

private:
    std::string identificador_;
    double ganhoDb_;
};

} // namespace estudio

#endif // ESTUDIO_TRILHA_AUDIO_HPP
