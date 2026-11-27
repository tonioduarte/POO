#ifndef ESTUDIO_SESSAO_GRAVACAO_HPP
#define ESTUDIO_SESSAO_GRAVACAO_HPP

#include <vector>
#include <string>
#include <cstddef>

namespace estudio {

// R9: Herança privada explícita de um contêiner da STL.
// Uma SessaoGravacao é feita com um vector de registros de takes, mas não é um vector.
class SessaoGravacao : private std::vector<std::string> {
public:
    explicit SessaoGravacao(std::string tituloSessao);

    // R9: Reexpondo seletivamente apenas os métodos de consulta que fazem sentido no domínio
    using std::vector<std::string>::size;
    using std::vector<std::string>::empty;

    // Operações exclusivas do domínio de estúdio com validações
    void registrarTake(std::string nomeArquivoTake);
    const std::string& obterTake(std::size_t indice) const;
    const std::string& obterTitulo() const noexcept;

    // R12: Operador membro de consulta indexada no domínio
    const std::string& operator[](std::size_t indice) const;

private:
    std::string tituloSessao_;
};

} // namespace estudio

#endif // ESTUDIO_SESSAO_GRAVACAO_HPP
