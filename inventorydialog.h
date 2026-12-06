#ifndef INVENTORYDIALOG_H
#define INVENTORYDIALOG_H

#include <QDialog>
#include "sols_core.hpp"

namespace Ui { class InventoryDialog; }

class InventoryDialog : public QDialog {
    Q_OBJECT
public:
    explicit InventoryDialog(SolsCore &coreRef, QWidget *parent = nullptr);
    ~InventoryDialog();
private slots:
    void onCloseBtnClicked();
private:
    Ui::InventoryDialog *ui;
    SolsCore &core;
};
#endif
