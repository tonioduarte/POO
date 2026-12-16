#include "janela_estudio.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>
#include <cstddef>
#include <optional>
#include <variant>

#include "estudio/configuracao_canal.hpp"
#include "estudio/erros_estudio.hpp"

JanelaEstudio::JanelaEstudio(QWidget* parent)
    : QWidget(parent),
      sessao_("Sessao_Estudio_GUI"),
      campoIdentificador_(new QLineEdit(this)),
      campoGanhoDb_(new QLineEdit(this)),
      campoTaxaHz_(new QLineEdit(this)),
      campoCanalMidi_(new QLineEdit(this)),
      campoIndice_(new QLineEdit(this)),
      botaoInterpretar_(new QPushButton("Registrar Canal", this)),
      botaoExigir_(new QPushButton("Exigir Configuracao", this)),
      botaoUltimo_(new QPushButton("Consultar Ultimo", this)),
      botaoAcessar_(new QPushButton("Acessar Indice", this)),
      listaRegistros_(new QListWidget(this)),
      rotuloResumo_(new QLabel(this)),
      rotuloStatus_(new QLabel("Pronto para configurar canais do estudio.", this)) {
    setWindowTitle(QString::fromStdString(sessao_.obterTitulo() + " [" + descreverDestino() + "]"));
    resize(720, 440);

    campoIdentificador_->setPlaceholderText("Canal (ex: Voz_Principal)");
    campoGanhoDb_->setPlaceholderText("Ganho dB");
    campoGanhoDb_->setText("-3.0");
    campoTaxaHz_->setPlaceholderText("Taxa Hz");
    campoTaxaHz_->setText("48000");
    campoCanalMidi_->setPlaceholderText("MIDI");
    campoCanalMidi_->setText("1");
    campoIndice_->setPlaceholderText("Indice");
    campoIndice_->setText("0");

    auto* layoutPrincipal = new QVBoxLayout(this);

    auto* layoutCampos = new QHBoxLayout();
    layoutCampos->addWidget(campoIdentificador_, 3);
    layoutCampos->addWidget(campoGanhoDb_, 1);
    layoutCampos->addWidget(campoTaxaHz_, 1);
    layoutCampos->addWidget(campoCanalMidi_, 1);

    auto* layoutBotoes = new QHBoxLayout();
    layoutBotoes->addWidget(botaoInterpretar_);
    layoutBotoes->addWidget(botaoExigir_);
    layoutBotoes->addWidget(botaoUltimo_);
    layoutBotoes->addWidget(campoIndice_);
    layoutBotoes->addWidget(botaoAcessar_);

    layoutPrincipal->addLayout(layoutCampos);
    layoutPrincipal->addLayout(layoutBotoes);
    layoutPrincipal->addWidget(listaRegistros_);
    layoutPrincipal->addWidget(rotuloResumo_);
    layoutPrincipal->addWidget(rotuloStatus_);

    connect(botaoInterpretar_, &QPushButton::clicked, this, &JanelaEstudio::aoInterpretarCanal);
    connect(botaoExigir_, &QPushButton::clicked, this, &JanelaEstudio::aoExigirCanal);
    connect(botaoUltimo_, &QPushButton::clicked, this, &JanelaEstudio::aoConsultarUltimo);
    connect(botaoAcessar_, &QPushButton::clicked, this, &JanelaEstudio::aoAcessarIndice);
    connect(campoIdentificador_, &QLineEdit::returnPressed, this, &JanelaEstudio::aoInterpretarCanal);

    atualizarListaDaSessao();
}

void JanelaEstudio::apresentarStatus(std::string_view mensagem) {
    rotuloStatus_->setText(QString::fromUtf8(mensagem.data(), static_cast<qsizetype>(mensagem.size())));
}

void JanelaEstudio::apresentarResumoSessao(std::string_view resumo) {
    rotuloResumo_->setText(QString::fromUtf8(resumo.data(), static_cast<qsizetype>(resumo.size())));
}

std::string JanelaEstudio::descreverDestino() const {
    return "Janela Qt";
}

void JanelaEstudio::atualizarListaDaSessao() {
    listaRegistros_->clear();
    for (std::size_t i = 0; i < sessao_.size(); ++i) {
        listaRegistros_->addItem(QString::fromStdString(sessao_[i]));
    }
    apresentarResumoSessao(sessao_.gerarResumo());
}

void JanelaEstudio::aoInterpretarCanal() {
    bool ganhoOk = false;
    bool taxaOk = false;
    bool midiOk = false;
    const double ganho = campoGanhoDb_->text().toDouble(&ganhoOk);
    const int taxa = campoTaxaHz_->text().toInt(&taxaOk);
    const int midi = campoCanalMidi_->text().toInt(&midiOk);

    if (!ganhoOk || !taxaOk || !midiOk) {
        apresentarStatus("Entrada nao numerica em ganho, taxa ou canal MIDI.");
        QMessageBox::warning(this, "Formato invalido", "Informe valores numericos para ganho, taxa e canal MIDI.");
        return;
    }

    const std::string identificador = campoIdentificador_->text().trimmed().toStdString();
    const auto resultado = estudio::interpretarConfiguracaoCanal(identificador, ganho, taxa, midi);

    if (const auto* cfg = std::get_if<estudio::ConfiguracaoCanal>(&resultado)) {
        const std::string registro = estudio::formatarConfiguracaoCanal(*cfg);
        sessao_.registrar(registro);
        atualizarListaDaSessao();
        apresentarStatus("Canal registrado: " + registro);
        campoIdentificador_->clear();
        return;
    }

    const auto motivo = std::get<estudio::MotivoRecusaCanal>(resultado);
    apresentarStatus(estudio::descrever(motivo));
}

void JanelaEstudio::aoExigirCanal() {
    bool ganhoOk = false;
    bool taxaOk = false;
    bool midiOk = false;
    const double ganho = campoGanhoDb_->text().toDouble(&ganhoOk);
    const int taxa = campoTaxaHz_->text().toInt(&taxaOk);
    const int midi = campoCanalMidi_->text().toInt(&midiOk);

    if (!ganhoOk || !taxaOk || !midiOk) {
        apresentarStatus("Entrada nao numerica em ganho, taxa ou canal MIDI.");
        QMessageBox::warning(this, "Formato invalido", "Informe valores numericos para ganho, taxa e canal MIDI.");
        return;
    }

    const std::string identificador = campoIdentificador_->text().trimmed().toStdString();
    try {
        const estudio::ConfiguracaoCanal cfg =
            estudio::exigirConfiguracaoCanal(identificador, ganho, taxa, midi);
        const std::string registro = estudio::formatarConfiguracaoCanal(cfg);
        sessao_.registrar(registro);
        atualizarListaDaSessao();
        apresentarStatus("Canal exigido e registrado: " + registro);
        campoIdentificador_->clear();
    } catch (const estudio::ErroConteudoCanal& e) {
        apresentarStatus(e.what());
        const QString detalhes = QString::fromUtf8(e.what()) +
                                 "\nMotivo: " + QString::fromUtf8(estudio::descrever(e.motivo()).data(),
                                                                  static_cast<qsizetype>(estudio::descrever(e.motivo()).size())) +
                                 "\nValor informado: " + QString::number(e.valorInformado());
        QMessageBox::warning(this, "Erro de Configuracao do Canal", detalhes);
    } catch (const estudio::ErroEstudio& e) {
        apresentarStatus(e.what());
        QMessageBox::critical(this, "Erro do Estudio", QString::fromUtf8(e.what()));
    }
}

void JanelaEstudio::aoConsultarUltimo() {
    const std::optional<std::string> ultimo = sessao_.obterUltimoRegistro();
    if (!ultimo.has_value()) {
        apresentarStatus("Sessao vazia: ultimo registro eh std::nullopt.");
        return;
    }
    apresentarStatus("Ultimo registro da sessao: " + *ultimo);
}

void JanelaEstudio::aoAcessarIndice() {
    bool indiceOk = false;
    const int indiceLido = campoIndice_->text().toInt(&indiceOk);
    if (!indiceOk || indiceLido < 0) {
        QMessageBox::warning(this, "Indice invalido", "Informe um numero inteiro nao negativo para o indice.");
        return;
    }

    try {
        const std::string& registro = sessao_.obter(static_cast<std::size_t>(indiceLido));
        apresentarStatus("Registro [" + std::to_string(indiceLido) + "]: " + registro);
    } catch (const estudio::ErroAcessoSessao& e) {
        apresentarStatus(e.what());
        const QString detalhes = QString::fromUtf8(e.what()) +
                                 "\nIndice solicitado: " + QString::number(e.indiceSolicitado()) +
                                 "\nTotal disponivel: " + QString::number(e.totalDisponivel());
        QMessageBox::warning(this, "Erro de Acesso na Sessao", detalhes);
    }
}
