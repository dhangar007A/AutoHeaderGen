#include "mainwindow.h"
#include <QApplication>
#include <QStyleFactory>
#include <QFile>
#include <QTextStream>

void setDarkTheme(QApplication &app) {
    app.setStyle(QStyleFactory::create("Fusion"));
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(25, 25, 25));
    darkPalette.setColor(QPalette::AlternateBase, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    app.setPalette(darkPalette);

    app.setStyleSheet(
        "QToolTip { color: #ffffff; background-color: #2a82da; border: 1px solid white; }"
        "QPushButton { background-color: #2a82da; color: white; border-radius: 4px; padding: 5px; min-width: 80px; }"
        "QPushButton:hover { background-color: #3292f2; }"
        "QPushButton:pressed { background-color: #1c5f9f; }"
        "QLineEdit { background-color: #191919; color: white; border: 1px solid #3a3a3a; padding: 4px; border-radius: 2px; }"
        "QListWidget { background-color: #191919; color: white; border: 1px solid #3a3a3a; }"
        "QTextEdit { background-color: #191919; color: #00ff00; border: 1px solid #3a3a3a; font-family: Consolas; }"
        "QProgressBar { border: 1px solid #3a3a3a; text-align: center; color: white; }"
        "QProgressBar::chunk { background-color: #2a82da; }"
    );
}

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    setDarkTheme(a);

    MainWindow w;
    w.setWindowTitle("AutoHeaderGen - C++ Header Generator");
    w.resize(800, 600);
    w.show();

    return a.exec();
}
