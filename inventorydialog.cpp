#include "inventorydialog.h"
#include "ui_inventorydialog.h"
#include <QRegularExpression>

InventoryDialog::InventoryDialog(SolsCore &coreRef, QWidget *parent)
    : QDialog(parent), ui(new Ui::InventoryDialog), core(coreRef) {
    ui->setupUi(this);
    setWindowTitle("Инвентарь аур");
    resize(420, 620);

    connect(ui->closeBtn, &QPushButton::clicked, this, &InventoryDialog::onCloseBtnClicked);

    QString invHtml = QString::fromStdString(core.get_colored_inventory_bbcode()).replace("_", " ");
    invHtml.replace(QRegularExpression("\\[color=(#[0-9a-fA-F]{6})\\]"), "<font color='\\1'><b>");
    invHtml.replace("[/color]", "</b></font>");
    invHtml.replace("\n", "<br>");
    ui->inventoryBrowser->setHtml("<div align='center'>" + invHtml + "</div>");
}

InventoryDialog::~InventoryDialog() { delete ui; }

void InventoryDialog::onCloseBtnClicked()
{
    accept();
}
