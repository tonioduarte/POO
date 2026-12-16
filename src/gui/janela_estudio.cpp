#include "janela_estudio.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

JanelaEstudio::JanelaEstudio(QWidget* parent)
    : QWidget(parent),
      campoIdentificador_(new QLineEdit(this)),
      campoGanhoDb_(new QLineEdit(this)),
      campoTaxaHz_(new QLineEdit(this)),
      campoCanalMidi_(new QLineEdit(this)),
      botaoAdicionar_(new QPushButton("Registrar Canal", this)),
      botaoExigir_(new QPushButton("Exigir Configuracao", this)),
      botaoUltimo_(new QPushButton("Consultar Ultimo", this)),
      listaRegistros_(new QListWidget(this)),
      rotuloStatus_(new QLabel("Pronto para registrar canais do estudio.", this)) {
    setWindowTitle("Estudio Musical");
    resize(640, 400);

    campoIdentificador_->setPlaceholderText("Canal (ex: Voz_Principal)");
    campoGanhoDb_->setPlaceholderText("Ganho dB (ex: -3.0)");
    campoGanhoDb_->setText("-3.0");
    campoTaxaHz_->setPlaceholderText("Taxa Hz (48000)");
    campoTaxaHz_->setText("48000");
    campoCanalMidi_->setPlaceholderText("MIDI (1..16)");
    campoCanalMidi_->setText("1");

    auto* layoutPrincipal = new QVBoxLayout(this);

    auto* layoutCampos = new QHBoxLayout();
    layoutCampos->addWidget(campoIdentificador_, 3);
    layoutCampos->addWidget(campoGanhoDb_, 1);
    layoutCampos->addWidget(campoTaxaHz_, 1);
    layoutCampos->addWidget(campoCanalMidi_, 1);

    auto* layoutBotoes = new QHBoxLayout();
    layoutBotoes->addWidget(botaoAdicionar_);
    layoutBotoes->addWidget(botaoExigir_);
    layoutBotoes->addWidget(botaoUltimo_);

    layoutPrincipal->addLayout(layoutCampos);
    layoutPrincipal->addLayout(layoutBotoes);
    layoutPrincipal->addWidget(listaRegistros_);
    layoutPrincipal->addWidget(rotuloStatus_);

    connect(botaoAdicionar_, &QPushButton::clicked, this, &JanelaEstudio::aoRegistrarEntrada);
    connect(botaoExigir_, &QPushButton::clicked, this, &JanelaEstudio::aoValidarEntrada);
    connect(botaoUltimo_, &QPushButton::clicked, this, &JanelaEstudio::aoConsultarUltimo);
    connect(campoIdentificador_, &QLineEdit::returnPressed, this, &JanelaEstudio::aoRegistrarEntrada);
}

void JanelaEstudio::aoRegistrarEntrada() {
    const QString nome = campoIdentificador_->text().trimmed();
    if (nome.isEmpty()) {
        rotuloStatus_->setText("Entrada invalida: identificador do canal vazio.");
        QMessageBox::warning(this, "Entrada invalida", "Informe o identificador do canal antes de registrar.");
        return;
    }

    const QString linha = nome + " (" + campoGanhoDb_->text().trimmed() + " dB, " +
                          campoTaxaHz_->text().trimmed() + " Hz, MIDI " +
                          campoCanalMidi_->text().trimmed() + ")";
    listaRegistros_->addItem(linha);
    rotuloStatus_->setText("Registrado: " + linha);
    campoIdentificador_->clear();
}

void JanelaEstudio::aoValidarEntrada() {
    bool ganhoOk = false;
    bool taxaOk = false;
    bool midiOk = false;
    const double ganho = campoGanhoDb_->text().toDouble(&ganhoOk);
    const int taxa = campoTaxaHz_->text().toInt(&taxaOk);
    const int midi = campoCanalMidi_->text().toInt(&midiOk);

    if (campoIdentificador_->text().trimmed().isEmpty() || !ganhoOk || !taxaOk || !midiOk) {
        QMessageBox::warning(this, "Erro de entrada", "Preencha identificador, ganho numerico, taxa e canal MIDI validos.");
        rotuloStatus_->setText("Falha na validacao dos campos numericos.");
        return;
    }

    if (ganho < -60.0 || ganho > 12.0 || (taxa != 44100 && taxa != 48000 && taxa != 96000) || midi < 1 || midi > 16) {
        QMessageBox::warning(this, "Parametro fora da faixa", "Um dos parametros do canal esta fora dos limites do estudio.");
        rotuloStatus_->setText("Parametro fora dos limites do estudio.");
        return;
    }

    aoRegistrarEntrada();
}

void JanelaEstudio::aoConsultarUltimo() {
    const int total = listaRegistros_->count();
    if (total == 0) {
        rotuloStatus_->setText("Nenhum canal registrado ainda.");
        return;
    }
    rotuloStatus_->setText("Ultimo item: " + listaRegistros_->item(total - 1)->text());
}
