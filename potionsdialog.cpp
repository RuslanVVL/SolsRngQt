#include "potionsdialog.h"
#include "ui_potionsdialog.h"

PotionsDialog::PotionsDialog(SolsCore &coreRef, QWidget *parent)
    : QDialog(parent), ui(new Ui::PotionsDialog), core(coreRef) {
    ui->setupUi(this);
    setWindowTitle("Зелья удачи");
    resize(380, 420);

    connect(ui->useHBtn, &QPushButton::clicked, this, &PotionsDialog::onUseHBtnClicked);
    connect(ui->useAllHBtn, &QPushButton::clicked, this, &PotionsDialog::onUseAllHBtnClicked);
    connect(ui->useGBtn, &QPushButton::clicked, this, &PotionsDialog::onUseGBtnClicked);
    connect(ui->useAllGBtn, &QPushButton::clicked, this, &PotionsDialog::onUseAllGBtnClicked);
    connect(ui->closeBtn, &QPushButton::clicked, this, &PotionsDialog::onCloseBtnClicked);

    refresh();
}

PotionsDialog::~PotionsDialog() { delete ui; }

void PotionsDialog::refresh() {
    ui->useHBtn->setText(QString("Heavenly (+150k): %1").arg(core.get_heavenly_count()));
    ui->useGBtn->setText(QString("Godlike (+400k): %1").arg(core.get_godlike_count()));
    ui->potionsStatusLabel->setText(QString("В запасе: H x%1 | G x%2\nАктивно бросков: H (%3) | G (%4)")
                                        .arg(core.get_heavenly_count()).arg(core.get_godlike_count())
                                        .arg(core.get_heavenly_active()).arg(core.get_godlike_active()));
}

void PotionsDialog::onUseHBtnClicked()
{
    if (core.use_heavenly(1)) refresh();
}

void PotionsDialog::onUseGBtnClicked()
{
    if (core.use_godlike(1)) refresh();
}

void PotionsDialog::onUseAllHBtnClicked()
{
    if (core.use_heavenly(core.get_heavenly_count())) refresh();
}

void PotionsDialog::onUseAllGBtnClicked()
{
    if (core.use_godlike(core.get_godlike_count())) refresh();
}

void PotionsDialog::onCloseBtnClicked()
{
    accept();
}
