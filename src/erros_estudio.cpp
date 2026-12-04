#include "estudio/erros_estudio.hpp"

namespace estudio {

ErroEstudio::ErroEstudio(const std::string& mensagem)
    : std::runtime_error(mensagem) {}

ErroConteudoCanal::ErroConteudoCanal(MotivoRecusaCanal motivo, double valorInformado)
    : ErroEstudio("Configuracao de canal invalida: " + std::string(descrever(motivo)) +
                  " (valor informado=" + std::to_string(valorInformado) + ")"),
      motivo_(motivo),
      valorInformado_(valorInformado) {}

MotivoRecusaCanal ErroConteudoCanal::motivo() const noexcept {
    return motivo_;
}

double ErroConteudoCanal::valorInformado() const noexcept {
    return valorInformado_;
}

ErroAcessoSessao::ErroAcessoSessao(std::size_t indiceSolicitado, std::size_t totalDisponivel)
    : ErroEstudio("Take indisponivel na sessao: indice " + std::to_string(indiceSolicitado) +
                  " fora de [0, " + std::to_string(totalDisponivel) + ")"),
      indiceSolicitado_(indiceSolicitado),
      totalDisponivel_(totalDisponivel) {}

std::size_t ErroAcessoSessao::indiceSolicitado() const noexcept {
    return indiceSolicitado_;
}

std::size_t ErroAcessoSessao::totalDisponivel() const noexcept {
    return totalDisponivel_;
}

}
