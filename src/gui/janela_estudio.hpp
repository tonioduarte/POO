#ifndef ESTUDIO_GUI_JANELA_ESTUDIO_HPP
#define ESTUDIO_GUI_JANELA_ESTUDIO_HPP

#include <QWidget>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

class JanelaEstudio final : public QWidget {
    Q_OBJECT

public:
    explicit JanelaEstudio(QWidget* parent = nullptr);
    ~JanelaEstudio() override = default;

private slots:
    void aoRegistrarEntrada();
    void aoValidarEntrada();
    void aoConsultarUltimo();

private:
    QLineEdit* campoIdentificador_;
    QLineEdit* campoGanhoDb_;
    QLineEdit* campoTaxaHz_;
    QLineEdit* campoCanalMidi_;
    QPushButton* botaoAdicionar_;
    QPushButton* botaoExigir_;
    QPushButton* botaoUltimo_;
    QListWidget* listaRegistros_;
    QLabel* rotuloStatus_;
};

#endif
