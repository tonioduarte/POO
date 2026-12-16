#include "estudio/configuracao_canal.hpp"
#include "estudio/erros_estudio.hpp"
#include <sstream>
#include <utility>

namespace estudio {

std::string_view descrever(MotivoRecusaCanal motivo) noexcept {
    switch (motivo) {
        case MotivoRecusaCanal::IdentificadorVazio:
            return "Identificador do canal nao pode ser vazio";
        case MotivoRecusaCanal::GanhoForaDaFaixa:
            return "Ganho em dB fora da faixa segura [-60.0, 12.0]";
        case MotivoRecusaCanal::TaxaAmostragemInvalida:
            return "Taxa de amostragem nao suportada (use 44100, 48000 ou 96000 Hz)";
        case MotivoRecusaCanal::CanalMidiInvalido:
            return "Canal MIDI fora do intervalo padrao [1, 16]";
    }
    return "Motivo desconhecido";
}

std::variant<ConfiguracaoCanal, MotivoRecusaCanal> interpretarConfiguracaoCanal(
    std::string_view identificador,
    double ganhoDb,
    int taxaAmostragemHz,
    int canalMidi) {
    if (identificador.empty()) {
        return MotivoRecusaCanal::IdentificadorVazio;
    }
    if (ganhoDb < -60.0 || ganhoDb > 12.0) {
        return MotivoRecusaCanal::GanhoForaDaFaixa;
    }
    if (taxaAmostragemHz != 44100 && taxaAmostragemHz != 48000 && taxaAmostragemHz != 96000) {
        return MotivoRecusaCanal::TaxaAmostragemInvalida;
    }
    if (canalMidi < 1 || canalMidi > 16) {
        return MotivoRecusaCanal::CanalMidiInvalido;
    }
    return ConfiguracaoCanal{std::string(identificador), ganhoDb, taxaAmostragemHz, canalMidi};
}

ConfiguracaoCanal exigirConfiguracaoCanal(
    std::string_view identificador,
    double ganhoDb,
    int taxaAmostragemHz,
    int canalMidi) {
    auto resultado = interpretarConfiguracaoCanal(identificador, ganhoDb, taxaAmostragemHz, canalMidi);
    if (auto* configuracao = std::get_if<ConfiguracaoCanal>(&resultado)) {
        return std::move(*configuracao);
    }

    const MotivoRecusaCanal motivo = std::get<MotivoRecusaCanal>(resultado);
    double valorErro = 0.0;
    if (motivo == MotivoRecusaCanal::GanhoForaDaFaixa) {
        valorErro = ganhoDb;
    } else if (motivo == MotivoRecusaCanal::TaxaAmostragemInvalida) {
        valorErro = static_cast<double>(taxaAmostragemHz);
    } else if (motivo == MotivoRecusaCanal::CanalMidiInvalido) {
        valorErro = static_cast<double>(canalMidi);
    }
    throw ErroConteudoCanal(motivo, valorErro);
}

std::string formatarConfiguracaoCanal(const ConfiguracaoCanal& configuracao) {
    std::ostringstream oss;
    oss << configuracao.identificador
        << " (" << configuracao.ganhoDb << " dB, "
        << configuracao.taxaAmostragemHz << " Hz, MIDI "
        << configuracao.canalMidi << ")";
    return oss.str();
}

std::string formatarResultadoInterpretacao(
    const std::variant<ConfiguracaoCanal, MotivoRecusaCanal>& resultado) {
    if (const auto* cfg = std::get_if<ConfiguracaoCanal>(&resultado)) {
        return "aceita: " + formatarConfiguracaoCanal(*cfg);
    }
    const MotivoRecusaCanal motivo = std::get<MotivoRecusaCanal>(resultado);
    return "recusada: " + std::string(descrever(motivo));
}

}
