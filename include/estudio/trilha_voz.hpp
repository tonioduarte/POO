#ifndef ESTUDIO_TRILHA_VOZ_HPP
#define ESTUDIO_TRILHA_VOZ_HPP

#include "estudio/trilha_audio.hpp"
#include <string>

namespace estudio {

// R7: Classe concreta final
// R13: Mantém contadores estáticos de instâncias (criados e vivos)
class TrilhaVoz final : public TrilhaAudio {
public:
    TrilhaVoz(std::string identificador, double ganhoDb, std::string vocalista, double duracaoSegundos);
    ~TrilhaVoz() override;

    // R7: Todas as funções sobrescritas usam override
    double calcularDuracaoSegundos() const override;
    std::string obterDescricaoTecnica() const override;

    const std::string& obterVocalista() const noexcept;

    // R13: Acesso aos contadores estáticos de ciclo de vida
    static int obterCriados() noexcept;
    static int obterVivos() noexcept;

private:
    std::string vocalista_;
    double duracaoSegundos_;

    static int criados_;
    static int vivos_;
};

} // namespace estudio

#endif // ESTUDIO_TRILHA_VOZ_HPP
