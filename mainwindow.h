#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include "sols_core.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
private slots:
    void onRollButtonClicked();
    void onAutoRollCheckToggled(bool checked);
    void onOpenInvBtnClicked();
    void onOpenPotionsBtnClicked();
    void onOpenGearsBtnClicked();
    void onAnimationTick();
    void onAboutClicked();
    void onQtClicked();
private:
    Ui::MainWindow *ui;
    SolsCore core;
    QTimer *animTimer;
    QTimer *autoRollTimer;
    int animStepsLeft = 0;

    void updateUi();
    void saveGame();
    void loadGame();
};
#endif
