#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnBrowseBinary_clicked();
    void on_btnBrowseOutput_clicked();
    void on_btnScan_clicked();
    void on_btnGenerate_clicked();

private:
    Ui::MainWindow *ui;
    QStringList m_exportedSymbols;

    void logMessage(const QString& msg);
};

#endif // MAINWINDOW_H
