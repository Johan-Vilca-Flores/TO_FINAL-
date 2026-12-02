#pragma once

#include "controller/ClinicaController.hpp"

#include <QMainWindow>

class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QTableWidget;

class ClinicaWindow final : public QMainWindow {
public:
    explicit ClinicaWindow();

private:
    void registrarConsulta();
    void actualizarTabla();

    ClinicaController controller_;
    QLineEdit* paciente_;
    QLineEdit* especialidad_;
    QLineEdit* busqueda_;
    QDoubleSpinBox* montoBase_;
    QComboBox* seguro_;
    QLabel* resumen_;
    QTableWidget* tabla_;
};
