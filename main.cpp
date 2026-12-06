#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    a.setStyleSheet(
        "QMainWindow, QDialog { background-color: #12151c; color: #eef2f7; font-size: 14px; }"
        "QLabel { color: #dce3ec; }"
        "QPushButton { background-color: #1f2532; color: #ffffff; border: 1px solid #353f52; "
        "border-radius: 8px; padding: 10px 14px; font-weight: bold; }"
        "QPushButton:hover { background-color: #2b3344; border-color: #5b8def; }"
        "QPushButton:pressed { background-color: #171c26; }"
        "QPushButton:disabled { background-color: #161920; color: #5c667a; }"
        "QPushButton#rollButton { background-color: #2563eb; border: 1px solid #3b82f6; font-size: 17px; padding: 12px; }"
        "QPushButton#rollButton:hover { background-color: #1d4ed8; }"
        "QCheckBox { spacing: 8px; color: #cbd5e1; font-size: 14px; }"
        "QTextBrowser, QScrollArea { background-color: #0e1117; border: 1px solid #2c3547; border-radius: 8px; }"
        );

    MainWindow w;
    w.show();
    return QApplication::exec();
}
