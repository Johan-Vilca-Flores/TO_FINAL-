#include "view/ClinicaWindow.hpp"

#include <QApplication>
#include <QMessageBox>

#include <exception>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("ClinicaMVC");

    try {
        ClinicaWindow ventana;
        ventana.show();
        return app.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Error al iniciar",
                              QString::fromUtf8(error.what()));
        return 1;
    }
}
