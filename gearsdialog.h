#ifndef GEARSDIALOG_H
#define GEARSDIALOG_H

#include <QDialog>
#include "sols_core.hpp"

namespace Ui { class GearsDialog; }

class GearsDialog : public QDialog {
    Q_OBJECT
public:
    explicit GearsDialog(SolsCore &coreRef, QWidget *parent = nullptr);
    ~GearsDialog();
private slots:
    void onCloseBtnClicked();
private:
    Ui::GearsDialog *ui;
    SolsCore &core;
    void rebuildList();
};
#endif
