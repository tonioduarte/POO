#ifndef ESTUDIO_TRILHA_BATERIA_HPP
#define ESTUDIO_TRILHA_BATERIA_HPP

#include "estudio/trilha_audio.hpp"
#include "estudio/contador_instancias.hpp"
#include <string>

namespace estudio {

class TrilhaBateria final : public TrilhaAudio, public ContadorInstancias<TrilhaBateria> {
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

}

#endif
