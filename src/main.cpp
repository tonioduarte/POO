#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "estudio/contrato.hpp"

#include "estudio/configuracao_canal.hpp"
#include "estudio/erros_estudio.hpp"
#include "estudio/exibidor_estudio.hpp"
#include "estudio/sessao_gravacao.hpp"
#include "estudio/trilha_audio.hpp"
#include "estudio/trilha_bateria.hpp"
#include "estudio/trilha_sintetizador.hpp"
#include "estudio/trilha_voz.hpp"

using namespace estudio;

class ExibidorTerminal final : public ExibidorEstudio {
public:
    void apresentarStatus(std::string_view mensagem) override {
        std::cout << " [" << descreverDestino() << "] " << mensagem << "\n";
    }

    void apresentarResumoSessao(std::string_view resumo) override {
        std::cout << " [" << descreverDestino() << "] " << resumo << "\n";
    }

    std::string descreverDestino() const override {
        return "Terminal";
    }
};

int main() {
    ExibidorTerminal exibidor;

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        std::vector<std::unique_ptr<TrilhaAudio>> acervo;
        acervo.push_back(std::make_unique<TrilhaVoz>("Voz_Principal", 0.0, "Elis Regina", 245.5));
        acervo.push_back(std::make_unique<TrilhaSintetizador>("Synth_Moog", -1.5, "Sawtooth", 64, 120, 1));
        acervo.push_back(std::make_unique<TrilhaBateria>("Bateria_Acustica", 1.0, 5, 245.5));

        for (const std::unique_ptr<TrilhaAudio>& trilha : acervo) {
            std::cout << " " << trilha->obterIdentificador() << ":\n";
            std::cout << "   " << trilha->gerarFichaTecnica() << "\n";
        }
    }

    std::cout << "=== 2. os operadores ===\n";
    {
        TrilhaVoz trilhaOperadores("Voz_Guia", -3.0, "Milton Nascimento", 310.0);

        std::cout << " [operator<< inicial]:\n " << trilhaOperadores << "\n";

        trilhaOperadores += 4.5;
        std::cout << " [apos operator+= (+4.5 dB)]:\n " << trilhaOperadores << "\n";

        SessaoGravacao sessao("Producao_Clube_da_Esquina");
        sessao.registrar("take_01_guia_violao.wav");
        sessao.registrar("take_02_voz_definitiva.wav");
        std::cout << " Sessao \"" << sessao.obterTitulo() << "\" com " << sessao.size() << " takes gravados.\n";
        std::cout << " Take inicial via operator[]: " << sessao[0] << "\n";
    }

    std::cout << "=== 3. os contadores ===\n";
    {
        auto voz1 = std::make_unique<TrilhaVoz>("Backing_01", -2.0, "Coral", 180.0);
        auto voz2 = std::make_unique<TrilhaVoz>("Backing_02", -2.0, "Coral", 180.0);

        std::cout << " dentro do escopo: TrilhaVoz vivos=" << TrilhaVoz::obterVivos()
                  << " criados=" << TrilhaVoz::obterCriados() << "\n";
    }
    std::cout << " depois do escopo: TrilhaVoz vivos=" << TrilhaVoz::obterVivos() << "\n";

    std::cout << "=== 4. os templates ===\n";
    {
        RegistroSessao<std::string> registroTakes("Gravacao_Album_V2");
        registroTakes.registrar("take_01_bateria.wav");
        registroTakes.registrar("take_02_baixo.wav");
        registroTakes.registrar("take_03_voz_final.wav");
        exibidor.apresentarResumoSessao(registroTakes.gerarResumo());
        std::cout << " [T1 string] primeiro=" << registroTakes[0] << "\n";

        RegistroSessao<double> medicoesPicoDb("Picos_Master_dBFS");
        medicoesPicoDb.registrar(-6.4);
        medicoesPicoDb.registrar(-3.2);
        medicoesPicoDb.registrar(-1.1);
        std::cout << " [T1 double] " << medicoesPicoDb.gerarResumo() << "\n";
        std::cout << " [T1 double] ultimo=" << *medicoesPicoDb.obterUltimoRegistro() << " dBFS\n";

        auto vozA = std::make_unique<TrilhaVoz>("Dobra_Voz_A", -1.0, "Tom Jobim", 195.0);
        auto vozB = std::make_unique<TrilhaVoz>("Dobra_Voz_B", -1.0, "Tom Jobim", 195.0);
        auto batA = std::make_unique<TrilhaBateria>("Bateria_Sala", 0.5, 8, 210.0);

        std::cout << " [CRTP TrilhaVoz] vivos=" << TrilhaVoz::obterVivos()
                  << " criados=" << TrilhaVoz::obterCriados() << "\n";
        std::cout << " [CRTP TrilhaBateria] vivos=" << TrilhaBateria::obterVivos()
                  << " criados=" << TrilhaBateria::obterCriados() << "\n";
    }

    std::cout << "=== 5. os erros ===\n";
    {
        exibidor.apresentarStatus(
            "entrada boa -> " + formatarResultadoInterpretacao(interpretarConfiguracaoCanal("Voz_Principal", -3.0, 48000, 1)));
        exibidor.apresentarStatus(
            "recusa 1 -> " + formatarResultadoInterpretacao(interpretarConfiguracaoCanal("", -3.0, 48000, 1)));
        exibidor.apresentarStatus(
            "recusa 2 -> " + formatarResultadoInterpretacao(interpretarConfiguracaoCanal("Guitarra_Solo", 18.5, 48000, 2)));
        exibidor.apresentarStatus(
            "recusa 3 -> " + formatarResultadoInterpretacao(interpretarConfiguracaoCanal("Teclado_Pad", -2.0, 22050, 3)));
        exibidor.apresentarStatus(
            "recusa 4 -> " + formatarResultadoInterpretacao(interpretarConfiguracaoCanal("Baixo_Synth", -1.0, 96000, 25)));

        SessaoGravacao sessaoVazia("Sessao_Ainda_Sem_Takes");
        const std::optional<std::string> ultimoTake = sessaoVazia.obterUltimoRegistro();
        std::cout << " [E2 optional] ultimo take em sessao vazia: "
                  << (ultimoTake.has_value() ? *ultimoTake : "nullopt") << "\n";

        try {
            (void)sessaoVazia.obter(0);
        } catch (const ErroAcessoSessao& e) {
            std::cout << " [E1 acesso] " << e.what()
                      << " | indice=" << e.indiceSolicitado()
                      << " total=" << e.totalDisponivel() << "\n";
        }

        const std::string_view canalTeste = "Synth_Lead";
        const double ganhoTeste = -4.0;
        const int taxaTeste = 22050;
        const int midiTeste = 4;

        const auto respostaPar = interpretarConfiguracaoCanal(canalTeste, ganhoTeste, taxaTeste, midiTeste);
        std::cout << " [E4 interpretar] "
                  << descrever(std::get<MotivoRecusaCanal>(respostaPar)) << "\n";

        try {
            (void)exigirConfiguracaoCanal(canalTeste, ganhoTeste, taxaTeste, midiTeste);
        } catch (const ErroConteudoCanal& e) {
            std::cout << " [E4 exigir] lancou ErroConteudoCanal: " << e.what()
                      << " | valor=" << e.valorInformado() << "\n";
        }
    }

    const int totalVivos = TrilhaVoz::obterVivos() + TrilhaBateria::obterVivos();
    std::cout << "vivos=" << totalVivos << "\n";

    return 0;
}
