#ifndef ESTUDIO_GUI_JANELA_ESTUDIO_HPP
#define ESTUDIO_GUI_JANELA_ESTUDIO_HPP

#include <QWidget>
#include <string>
#include <string_view>

#include "estudio/exibidor_estudio.hpp"
#include "estudio/sessao_gravacao.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

class JanelaEstudio final : public QWidget, public estudio::ExibidorEstudio {
    Q_OBJECT

public:
    explicit JanelaEstudio(QWidget* parent = nullptr);
    ~JanelaEstudio() override = default;

    void apresentarStatus(std::string_view mensagem) override;
    void apresentarResumoSessao(std::string_view resumo) override;
    std::string descreverDestino() const override;

private slots:
    void aoInterpretarCanal();
    void aoExigirCanal();
    void aoConsultarUltimo();
    void aoAcessarIndice();

private:
    void atualizarListaDaSessao();

    estudio::SessaoGravacao sessao_;
    QLineEdit* campoIdentificador_;
    QLineEdit* campoGanhoDb_;
    QLineEdit* campoTaxaHz_;
    QLineEdit* campoCanalMidi_;
    QLineEdit* campoIndice_;
    QPushButton* botaoInterpretar_;
    QPushButton* botaoExigir_;
    QPushButton* botaoUltimo_;
    QPushButton* botaoAcessar_;
    QListWidget* listaRegistros_;
    QLabel* rotuloResumo_;
    QLabel* rotuloStatus_;
};

#endif
