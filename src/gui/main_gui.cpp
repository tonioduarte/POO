#include <QApplication>

#include "janela_estudio.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaEstudio janela;
    janela.show();

    return app.exec();
}
