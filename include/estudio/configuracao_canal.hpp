#ifndef ESTUDIO_CONFIGURACAO_CANAL_HPP
#define ESTUDIO_CONFIGURACAO_CANAL_HPP

#include <string>
#include <string_view>
#include <variant>

namespace estudio {

enum class MotivoRecusaCanal {
    IdentificadorVazio,
    GanhoForaDaFaixa,
    TaxaAmostragemInvalida,
    CanalMidiInvalido
};

struct ConfiguracaoCanal {
    std::string identificador;
    double ganhoDb;
    int taxaAmostragemHz;
    int canalMidi;
};

std::string_view descrever(MotivoRecusaCanal motivo) noexcept;

std::variant<ConfiguracaoCanal, MotivoRecusaCanal> interpretarConfiguracaoCanal(
    std::string_view identificador,
    double ganhoDb,
    int taxaAmostragemHz,
    int canalMidi);

ConfiguracaoCanal exigirConfiguracaoCanal(
    std::string_view identificador,
    double ganhoDb,
    int taxaAmostragemHz,
    int canalMidi);

std::string formatarConfiguracaoCanal(const ConfiguracaoCanal& configuracao);

std::string formatarResultadoInterpretacao(
    const std::variant<ConfiguracaoCanal, MotivoRecusaCanal>& resultado);

}

#endif
