#ifndef ESTUDIO_SESSAO_GRAVACAO_HPP
#define ESTUDIO_SESSAO_GRAVACAO_HPP

#include "estudio/erros_estudio.hpp"
#include <cstddef>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace estudio {

template <typename T>
class RegistroSessao : private std::vector<T> {
    static_assert(!std::is_pointer_v<T>,
                  "RegistroSessao nao aceita ponteiros: a sessao deve possuir os registros por valor para evitar referencias pendentes.");
    static_assert(std::is_copy_constructible_v<T>,
                  "RegistroSessao exige tipos copiaveis: o historico replica entradas por valor, proibindo trilhas fisicas unicas.");

public:
    explicit RegistroSessao(std::string tituloSessao)
        : std::vector<T>(), tituloSessao_(std::move(tituloSessao)) {}

    using std::vector<T>::size;
    using std::vector<T>::empty;

    void registrar(T entrada) {
        this->push_back(std::move(entrada));
    }

    const T& obter(std::size_t indice) const {
        if (indice >= this->size()) {
            throw ErroAcessoSessao(indice, this->size());
        }
        return std::vector<T>::operator[](indice);
    }

    const T& operator[](std::size_t indice) const {
        return obter(indice);
    }

    std::optional<T> obterUltimoRegistro() const {
        if (this->empty()) {
            return std::nullopt;
        }
        return this->back();
    }

    std::string gerarResumo() const {
        if constexpr (std::is_arithmetic_v<T>) {
            double soma = 0.0;
            double maximo = 0.0;
            bool primeiro = true;
            for (const T& entrada : *this) {
                const double valor = static_cast<double>(entrada);
                soma += valor;
                if (primeiro || valor > maximo) {
                    maximo = valor;
                    primeiro = false;
                }
            }
            const double media = this->empty() ? 0.0 : soma / static_cast<double>(this->size());
            return "Sessao numerica \"" + tituloSessao_ + "\" (" + std::to_string(this->size()) +
                   " medicoes, media=" + std::to_string(media) + ", pico=" + std::to_string(maximo) + ")";
        } else {
            std::size_t totalCaracteres = 0;
            for (const T& entrada : *this) {
                totalCaracteres += entrada.size();
            }
            const std::string ultimo = this->empty() ? "(vazio)" : this->back();
            return "Sessao textual \"" + tituloSessao_ + "\" (" + std::to_string(this->size()) +
                   " takes, ultimo=\"" + ultimo + "\", chars=" + std::to_string(totalCaracteres) + ")";
        }
    }

    const std::string& obterTitulo() const noexcept {
        return tituloSessao_;
    }

private:
    std::string tituloSessao_;
};

using SessaoGravacao = RegistroSessao<std::string>;

}

#endif
