#include "view/ClinicaWindow.hpp"

#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>
#include <QWidget>

#include <iomanip>
#include <memory>
#include <sstream>
#include <string>

namespace {

QString textoSeguro(const std::string& texto) {
    return QString::fromUtf8(texto.c_str());
}

QString formatoMonto(double monto) {
    std::ostringstream salida;
    salida << std::fixed << std::setprecision(2) << monto;
    return QString::fromStdString(salida.str());
}

} // namespace

ClinicaWindow::ClinicaWindow()
    : controller_(),
      paciente_(new QLineEdit),
      especialidad_(new QLineEdit),
      busqueda_(new QLineEdit),
      montoBase_(new QDoubleSpinBox),
      seguro_(new QComboBox),
      resumen_(new QLabel),
      tabla_(new QTableWidget) {
    setWindowTitle("Sistema de Gestion Clinica");
    resize(1000, 620);

    auto* contenido = new QWidget(this);
    auto* layout = new QVBoxLayout(contenido);
    auto* formulario = new QFormLayout;

    paciente_->setPlaceholderText("Nombre del paciente");
    especialidad_->setPlaceholderText("Ejemplo: Medicina general");
    montoBase_->setRange(0.01, 1000000000.00);
    montoBase_->setDecimals(2);
    montoBase_->setValue(100.00);
    montoBase_->setPrefix("S/ ");
    seguro_->addItem("Particular (sin descuento)");
    seguro_->addItem("Seguro privado (20% de descuento)");
    seguro_->addItem("SIS (50% de descuento)");

    formulario->addRow("Paciente:", paciente_);
    formulario->addRow("Especialidad:", especialidad_);
    formulario->addRow("Tarifa base:", montoBase_);
    formulario->addRow("Tipo de seguro:", seguro_);
    layout->addLayout(formulario);

    auto* botonRegistrar = new QPushButton("Registrar consulta");
    layout->addWidget(botonRegistrar);

    auto* tituloHistorial = new QLabel("Consultas registradas");
    layout->addWidget(tituloHistorial);
    layout->addWidget(resumen_);
    busqueda_->setPlaceholderText("Buscar por nombre completo o parcial");
    layout->addWidget(busqueda_);

    tabla_->setColumnCount(6);
    tabla_->setHorizontalHeaderLabels(
        {"ID", "Paciente", "Especialidad", "Seguro", "Tarifa base", "A pagar"});
    tabla_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla_->setSelectionMode(QAbstractItemView::SingleSelection);
    tabla_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(tabla_);

    setCentralWidget(contenido);

    connect(botonRegistrar, &QPushButton::clicked, this,
            [this]() { registrarConsulta(); });
    connect(busqueda_, &QLineEdit::textChanged, this,
            [this](const QString&) { actualizarTabla(); });

    actualizarTabla();
}

void ClinicaWindow::registrarConsulta() {
    const std::string nombre = paciente_->text().trimmed().toStdString();
    const std::string especialidad = especialidad_->text().trimmed().toStdString();
    if (nombre.empty() || especialidad.empty()) {
        QMessageBox::warning(this, "Datos incompletos",
                             "Ingresa el paciente y la especialidad.");
        return;
    }

    std::unique_ptr<TarifaStrategy> tarifa;
    switch (seguro_->currentIndex()) {
    case 0:
        tarifa = std::make_unique<TarifaParticular>();
        break;
    case 1:
        tarifa = std::make_unique<TarifaSeguroPrivado>();
        break;
    default:
        tarifa = std::make_unique<TarifaSeguroSIS>();
        break;
    }

    try {
        const Consulta consulta = controller_.registrarConsulta(
            nombre, especialidad, montoBase_->value(), *tarifa);
        actualizarTabla();
        paciente_->clear();
        especialidad_->clear();
        paciente_->setFocus();

        QMessageBox::information(
            this, "Consulta registrada",
            QString("Codigo: %1\nA pagar: S/ %2")
                .arg(consulta.id)
                .arg(formatoMonto(consulta.montoFinal)));
    } catch (const std::exception& error) {
        QMessageBox::critical(this, "Error al registrar",
                              textoSeguro(error.what()));
    }
}

void ClinicaWindow::actualizarTabla() {
    const QString filtro = busqueda_->text().trimmed();
    tabla_->setRowCount(0);
    resumen_->setText(
        QString("Consultas registradas: %1 | Total facturado: S/ %2")
            .arg(controller_.consultas().size())
            .arg(formatoMonto(controller_.totalFacturado())));

    for (const auto& consulta : controller_.consultas()) {
        if (!textoSeguro(consulta.paciente).contains(filtro, Qt::CaseInsensitive)) {
            continue;
        }

        const int fila = tabla_->rowCount();
        tabla_->insertRow(fila);
        const QStringList valores = {
            QString::number(consulta.id),
            textoSeguro(consulta.paciente),
            textoSeguro(consulta.especialidad),
            textoSeguro(consulta.aseguradora),
            formatoMonto(consulta.montoBase),
            formatoMonto(consulta.montoFinal)};

        for (int columna = 0; columna < valores.size(); ++columna) {
            tabla_->setItem(fila, columna, new QTableWidgetItem(valores[columna]));
        }
    }
}
