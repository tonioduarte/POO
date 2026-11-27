#ifndef ESTUDIO_TRILHA_BATERIA_HPP
#define ESTUDIO_TRILHA_BATERIA_HPP

#include "estudio/trilha_audio.hpp"
#include <string>

namespace estudio {

// R7: Classe concreta final
// Fornece o terceiro tipo polimórfico concreto para o acervo exigido em R10
class TrilhaBateria final : public TrilhaAudio {
public:
    TrilhaBateria(std::string identificador, double ganhoDb, int quantidadePecas, double duracaoSegundos);
    ~TrilhaBateria() override = default;

    double calcularDuracaoSegundos() const override;
    std::string obterDescricaoTecnica() const override;

    int obterQuantidadePecas() const noexcept;

private:
    int quantidadePecas_;
    double duracaoSegundos_;
};

} // namespace estudio

#endif // ESTUDIO_TRILHA_BATERIA_HPP
