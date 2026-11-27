#include <iostream>
#include <memory>
#include <vector>

// R14: O cabeçalho de contrato estático é incluído aqui para validar os tipos na compilação
#include "estudio/contrato.hpp"

#include "estudio/trilha_audio.hpp"
#include "estudio/trilha_voz.hpp"
#include "estudio/trilha_sintetizador.hpp"
#include "estudio/trilha_bateria.hpp"
#include "estudio/sessao_gravacao.hpp"

using namespace estudio;

int main() {
    // =========================================================================
    // === 1. o acervo polimorfico ===
    // =========================================================================
    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        // R10: std::vector<std::unique_ptr<Base>> com pelo menos 3 objetos de tipos diferentes
        // Criados com std::make_unique, sem new ou delete
        std::vector<std::unique_ptr<TrilhaAudio>> acervo;
        acervo.push_back(std::make_unique<TrilhaVoz>("Voz_Principal", 0.0, "Elis Regina", 245.5));
        acervo.push_back(std::make_unique<TrilhaSintetizador>("Synth_Moog", -1.5, "Sawtooth", 64, 120, 1));
        acervo.push_back(std::make_unique<TrilhaBateria>("Bateria_Acustica", 1.0, 5, 245.5));

        // Percorrido por ponteiro base chamando funções virtuais, sem if de tipo e sem dynamic_cast
        for (const std::unique_ptr<TrilhaAudio>& trilha : acervo) {
            std::cout << " " << trilha->obterIdentificador() << ":\n";
            std::cout << "   " << trilha->gerarFichaTecnica() << "\n";
        }
    }

    // =========================================================================
    // === 2. os operadores ===
    // =========================================================================
    std::cout << "=== 2. os operadores ===\n";
    {
        TrilhaVoz trilhaOperadores("Voz_Guia", -3.0, "Milton Nascimento", 310.0);

        // R12: operator<< (função livre) em uso
        std::cout << " [operator<< inicial]:\n " << trilhaOperadores << "\n";

        // R12: operator+= (função membro) alterando o objeto da esquerda e retornando referência
        trilhaOperadores += 4.5;
        std::cout << " [apos operator+= (+4.5 dB)]:\n " << trilhaOperadores << "\n";

        // Coleção SessaoGravacao (R9) com operador membro operator[]
        SessaoGravacao sessao("Producao_Clube_da_Esquina");
        sessao.registrarTake("take_01_guia_violao.wav");
        sessao.registrarTake("take_02_voz_definitiva.wav");
        std::cout << " Sessao \"" << sessao.obterTitulo() << "\" com " << sessao.size() << " takes gravados.\n";
        std::cout << " Take inicial via operator[]: " << sessao[0] << "\n";
    }

    // =========================================================================
    // === 3. os contadores ===
    // =========================================================================
    std::cout << "=== 3. os contadores ===\n";
    {
        // R13: Objetos no escopo controlado para testar contadores estáticos
        auto voz1 = std::make_unique<TrilhaVoz>("Backing_01", -2.0, "Coral", 180.0);
        auto voz2 = std::make_unique<TrilhaVoz>("Backing_02", -2.0, "Coral", 180.0);

        std::cout << " dentro do escopo: TrilhaVoz vivos=" << TrilhaVoz::obterVivos()
                  << " criados=" << TrilhaVoz::obterCriados() << "\n";
    }
    std::cout << " depois do escopo: TrilhaVoz vivos=" << TrilhaVoz::obterVivos() << "\n";

    // Linha final mandatória exigida pelo portão (R4 / R13)
    std::cout << "vivos=" << TrilhaVoz::obterVivos() << "\n";

    return 0;
}
