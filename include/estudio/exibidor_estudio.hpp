#ifndef ESTUDIO_EXIBIDOR_ESTUDIO_HPP
#define ESTUDIO_EXIBIDOR_ESTUDIO_HPP

#include <string>
#include <string_view>

namespace estudio {

class ExibidorEstudio {
public:
    virtual ~ExibidorEstudio() = default;

    virtual void apresentarStatus(std::string_view mensagem) = 0;
    virtual void apresentarResumoSessao(std::string_view resumo) = 0;
    virtual std::string descreverDestino() const = 0;
};

}

#endif
