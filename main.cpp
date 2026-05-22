#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setQuitOnLastWindowClosed(false);

    app.setWindowIcon(QIcon(":/images/neon_clock.png"));

    MainWindow w;
    w.show();

    return app.exec();
}
