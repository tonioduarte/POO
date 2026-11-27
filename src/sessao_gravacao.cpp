#include "estudio/sessao_gravacao.hpp"
#include <utility>
#include <stdexcept>

namespace estudio {

SessaoGravacao::SessaoGravacao(std::string tituloSessao)
    : std::vector<std::string>(), tituloSessao_(std::move(tituloSessao)) {}

void SessaoGravacao::registrarTake(std::string nomeArquivoTake) {
    // Adiciona o take cronologicamente no fim da sessão
    this->push_back(std::move(nomeArquivoTake));
}

const std::string& SessaoGravacao::obterTake(std::size_t indice) const {
    if (indice >= this->size()) {
        throw std::out_of_range("Indice de take invalido na sessao de gravacao");
    }
    // Acessa o elemento do contêiner base std::vector<std::string>
    return std::vector<std::string>::operator[](indice);
}

const std::string& SessaoGravacao::obterTitulo() const noexcept {
    return tituloSessao_;
}

const std::string& SessaoGravacao::operator[](std::size_t indice) const {
    return obterTake(indice);
}

} // namespace estudio
