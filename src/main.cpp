#include "MainWindow.h"

#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QCoreApplication::setApplicationName("LEGEND Studio");
    QCoreApplication::setOrganizationName("LEGEND");
    QCoreApplication::setApplicationVersion("0.1.0");

    MainWindow window;
    window.show();
    return app.exec();
}
