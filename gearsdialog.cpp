#include "gearsdialog.h"
#include "ui_gearsdialog.h"
#include <QPushButton>
#include <QVBoxLayout>

GearsDialog::GearsDialog(SolsCore &coreRef, QWidget *parent)
    : QDialog(parent), ui(new Ui::GearsDialog), core(coreRef) {
    ui->setupUi(this);
    setWindowTitle("Мастерская перчаток");
    resize(460, 680);

    connect(ui->closeBtn, &QPushButton::clicked, this, &GearsDialog::onCloseBtnClicked);

    if (!ui->gearsLayout->widget()->layout()) {
        new QVBoxLayout(ui->gearsLayout->widget());
    }
    rebuildList();
}

GearsDialog::~GearsDialog() { delete ui; }

void GearsDialog::rebuildList() {
    QLayout *layout = ui->gearsLayout->widget()->layout();
    QLayoutItem *child;
    while ((child = layout->takeAt(0)) != nullptr) {
        delete child->widget();
        delete child;
    }

    for (const auto &gName : core.get_all_gear_names()) {
        QString text = QString::fromStdString(core.get_gear_info(gName)).replace("_", " ");
        QPushButton *btn = new QPushButton(text);
        connect(btn, &QPushButton::clicked, [this, gName]() {
            if (core.craft_or_equip_gear(gName)) {
                rebuildList();
            }
        });
        layout->addWidget(btn);
    }
}

void GearsDialog::onCloseBtnClicked()
{
    accept();
}
