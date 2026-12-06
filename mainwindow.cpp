#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "inventorydialog.h"
#include "potionsdialog.h"
#include "gearsdialog.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    setWindowTitle("Sol's RNG");
    resize(420, 620);

    connect(ui->action, &QAction::triggered, this, &MainWindow::onAboutClicked);
    connect(ui->actionabout_Qt, &QAction::triggered, this, &MainWindow::onQtClicked);
    connect(ui->rollButton, &QPushButton::clicked, this, &MainWindow::onRollButtonClicked);
    connect(ui->autoRollCheck, &QCheckBox::toggled, this, &MainWindow::onAutoRollCheckToggled);
    connect(ui->openInvBtn, &QPushButton::clicked, this, &MainWindow::onOpenInvBtnClicked);
    connect(ui->openPotionsBtn, &QPushButton::clicked, this, &MainWindow::onOpenPotionsBtnClicked);
    connect(ui->openGearsBtn, &QPushButton::clicked, this, &MainWindow::onOpenGearsBtnClicked);

    loadGame();

    animTimer = new QTimer(this);
    connect(animTimer, &QTimer::timeout, this, &MainWindow::onAnimationTick);

    autoRollTimer = new QTimer(this);
    autoRollTimer->setSingleShot(true);
    connect(autoRollTimer, &QTimer::timeout, this, &MainWindow::onRollButtonClicked);

    updateUi();
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::saveGame() {
    QFile file("save_qt.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << QString::fromStdString(core.export_save_data());
    }
}

void MainWindow::loadGame() {
    QFile file("save_qt.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        core.import_save_data(in.readAll().toStdString());
    }
}

void MainWindow::updateUi() {
    QString gearName = (core.get_equipped_gear() == "None")
    ? "-" : QString::fromStdString(core.get_equipped_gear()).replace("_", " ");
    QString stats = QString("Бросков: %1\nПерчатка:\n%2").arg(core.get_roll_count()).arg(gearName);

    int hAct = core.get_heavenly_active();
    int gAct = core.get_godlike_active();
    if (hAct > 0 || gAct > 0) {
        stats += QString("\n[H: %1 | G: %2]").arg(hAct).arg(gAct);
    }
    ui->statsLabel->setText(stats);
}

void MainWindow::onRollButtonClicked()
{
    if (animTimer->isActive()) return;
    ui->rollButton->setEnabled(false);

    if (ui->quickRollCheck->isChecked()) {
        animStepsLeft = 0;
        onAnimationTick();
    } else {
        animStepsLeft = 8;
        int interval = static_cast<int>(65 / core.get_roll_speed_multiplier());
        animTimer->start(std::max(15, interval));
    }
}

void MainWindow::onAnimationTick()
{
    if (animStepsLeft > 0) {
        std::string previewName = core.get_random_preview();
        ui->resultLabel->setText(QString::fromStdString(previewName).replace("_", " "));
        ui->resultLabel->setStyleSheet(QString("font-size: 24px; font-weight: bold; color: %1;")
                                           .arg(QString::fromStdString(core.get_aura_color(previewName))));
        animStepsLeft--;
        return;
    }

    animTimer->stop();
    Word finalWord = core.roll();
    ui->resultLabel->setText(QString::fromStdString(finalWord.name).replace("_", " "));
    ui->resultLabel->setStyleSheet(QString("font-size: 24px; font-weight: bold; color: %1;")
                                       .arg(QString::fromStdString(core.get_aura_color(finalWord.name))));

    saveGame();
    updateUi();
    ui->rollButton->setEnabled(true);

    if (ui->autoRollCheck->isChecked()) {
        int pause = static_cast<int>(150 / core.get_roll_speed_multiplier());
        autoRollTimer->start(std::max(30, pause));
    }
}

void MainWindow::onAutoRollCheckToggled(bool checked)
{
    if (checked && !animTimer->isActive()) onRollButtonClicked();
}

void MainWindow::onOpenInvBtnClicked()
{
    InventoryDialog dlg(core, this);
    dlg.exec();
}

void MainWindow::onOpenPotionsBtnClicked()
{
    PotionsDialog dlg(core, this);
    dlg.exec();
    saveGame();
    updateUi();
}

void MainWindow::onOpenGearsBtnClicked()
{
    GearsDialog dlg(core, this);
    dlg.exec();
    saveGame();
    updateUi();
}

void MainWindow::onAboutClicked()
{
    QMessageBox::about(this, "О программе",
    "<h2>Sol's RNG<h2>"
    "<p><b>Разработчик:</b> Руслан</p>"
    "<p><b>Версия программы:</b> 1.3</p>");
}

void MainWindow::onQtClicked()
{
    QMessageBox::aboutQt(this, "О программе Qt");
}
