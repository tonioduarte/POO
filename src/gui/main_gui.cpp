#include <QApplication>
#include <QString>
#include <QWidget>

#include "estudio/sessao_gravacao.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    estudio::SessaoGravacao sessao("Estudio Musical");
    QWidget janela;
    janela.setWindowTitle(QString::fromStdString(sessao.obterTitulo()));
    janela.resize(480, 320);
    janela.show();

    return app.exec();
}
