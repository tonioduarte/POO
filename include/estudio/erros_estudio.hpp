#ifndef ESTUDIO_ERROS_ESTUDIO_HPP
#define ESTUDIO_ERROS_ESTUDIO_HPP

#include "estudio/configuracao_canal.hpp"
#include <cstddef>
#include <stdexcept>
#include <string>

namespace estudio {

class ErroEstudio : public std::runtime_error {
public:
    explicit ErroEstudio(const std::string& mensagem);
};

class ErroConteudoCanal final : public ErroEstudio {
public:
    ErroConteudoCanal(MotivoRecusaCanal motivo, double valorInformado);

    MotivoRecusaCanal motivo() const noexcept;
    double valorInformado() const noexcept;

private:
    MotivoRecusaCanal motivo_;
    double valorInformado_;
};

class ErroAcessoSessao final : public ErroEstudio {
public:
    ErroAcessoSessao(std::size_t indiceSolicitado, std::size_t totalDisponivel);

    std::size_t indiceSolicitado() const noexcept;
    std::size_t totalDisponivel() const noexcept;

private:
    std::size_t indiceSolicitado_;
    std::size_t totalDisponivel_;
};

}

#endif
