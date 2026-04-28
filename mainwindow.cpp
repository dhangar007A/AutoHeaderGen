#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "parser.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QTextStream>
#include <QMessageBox>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->progressBar->setValue(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnBrowseBinary_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Select Binary File", "", "Shared Libraries (*.dll *.so);;All Files (*.*)");
    if (!filePath.isEmpty()) {
        ui->txtBinaryPath->setText(filePath);
        logMessage("Selected binary: " + filePath);
    }
}

void MainWindow::on_btnBrowseOutput_clicked()
{
    QString dirPath = QFileDialog::getExistingDirectory(this, "Select Output Directory", "");
    if (!dirPath.isEmpty()) {
        ui->txtOutputDir->setText(dirPath);
        logMessage("Selected output directory: " + dirPath);
    }
}

void MainWindow::on_btnScan_clicked()
{
    QString binaryPath = ui->txtBinaryPath->text();
    if (binaryPath.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select a binary file first.");
        return;
    }

    ui->listSymbols->clear();
    m_exportedSymbols.clear();
    ui->progressBar->setValue(10);
    logMessage("Starting scan...");

    Parser parser;
    connect(&parser, &Parser::logMessage, this, &MainWindow::logMessage);
    
    // In a production app, scanning might be done in a separate thread.
    // Since these standard commands are quick, we run synchronously here.
    m_exportedSymbols = parser.parseBinary(binaryPath);
    ui->progressBar->setValue(70);

    for (const QString &sym : m_exportedSymbols) {
        ui->listSymbols->addItem(sym);
    }

    ui->progressBar->setValue(100);
    logMessage(QString("Scan completed. Found %1 symbols.").arg(m_exportedSymbols.size()));
}

void MainWindow::on_btnGenerate_clicked()
{
    if (m_exportedSymbols.isEmpty()) {
        QMessageBox::warning(this, "Warning", "No symbols to generate. Please scan a binary first.");
        return;
    }

    QString outDir = ui->txtOutputDir->text();
    if (outDir.isEmpty()) {
        QMessageBox::warning(this, "Warning", "Please select an output directory.");
        return;
    }

    QString fileName = "GeneratedHeader.h";
    QString fullPath = outDir + "/" + fileName;

    QFile file(fullPath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Error", "Could not open file for writing: " + fullPath);
        return;
    }

    QTextStream out(&file);
    out << "#ifndef GENERATED_HEADER_H\n";
    out << "#define GENERATED_HEADER_H\n\n";
    out << "extern \"C\" {\n";

    for (const QString &sym : m_exportedSymbols) {
        // Simple C-style void function declaration. Advanced usage would try to demangle.
        out << "    void " << sym << "();\n";
    }

    out << "}\n\n";
    out << "#endif // GENERATED_HEADER_H\n";
    
    file.close();
    
    logMessage("Successfully generated header file at: " + fullPath);
    QMessageBox::information(this, "Success", "Header generated successfully!");
}

void MainWindow::logMessage(const QString& msg)
{
    QString timeStr = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->txtLogs->append(QString("[%1] %2").arg(timeStr, msg));
}
