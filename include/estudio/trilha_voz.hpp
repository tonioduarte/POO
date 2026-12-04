#ifndef ESTUDIO_TRILHA_VOZ_HPP
#define ESTUDIO_TRILHA_VOZ_HPP

#include "estudio/trilha_audio.hpp"
#include "estudio/contador_instancias.hpp"
#include <string>

namespace estudio {

class TrilhaVoz final : public TrilhaAudio, public ContadorInstancias<TrilhaVoz> {
public:
    TrilhaVoz(std::string identificador, double ganhoDb, std::string vocalista, double duracaoSegundos);
    ~TrilhaVoz() override = default;

    double calcularDuracaoSegundos() const override;
    std::string obterDescricaoTecnica() const override;

    const std::string& obterVocalista() const noexcept;

private:
    std::string vocalista_;
    double duracaoSegundos_;
};

}

#endif
