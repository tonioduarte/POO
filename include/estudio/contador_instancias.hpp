#ifndef ESTUDIO_CONTADOR_INSTANCIAS_HPP
#define ESTUDIO_CONTADOR_INSTANCIAS_HPP

namespace estudio {

template <typename T>
class ContadorInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

    static int obterVivos() noexcept {
        return vivos;
    }

    static int obterCriados() noexcept {
        return criados;
    }

protected:
    ContadorInstancias() noexcept {
        ++criados;
        ++vivos;
    }

    ContadorInstancias(const ContadorInstancias&) noexcept {
        ++criados;
        ++vivos;
    }

    ContadorInstancias(ContadorInstancias&&) noexcept {
        ++criados;
        ++vivos;
    }

    ~ContadorInstancias() noexcept {
        --vivos;
    }

    ContadorInstancias& operator=(const ContadorInstancias&) noexcept = default;
    ContadorInstancias& operator=(ContadorInstancias&&) noexcept = default;
};

}

#endif
