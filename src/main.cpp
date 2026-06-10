#include "app/MainWindow.h"

#include <QApplication>
#include <QStyleFactory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("MedicalImageToolkit");
    QApplication::setOrganizationName("MedicalImageToolkit");
    QApplication::setStyle(QStyleFactory::create("Fusion"));

    mit::MainWindow window;
    window.show();
    return app.exec();
}
