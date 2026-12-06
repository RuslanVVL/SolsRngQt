#ifndef POTIONSDIALOG_H
#define POTIONSDIALOG_H

#include <QDialog>
#include "sols_core.hpp"

namespace Ui { class PotionsDialog; }

class PotionsDialog : public QDialog {
    Q_OBJECT
public:
    explicit PotionsDialog(SolsCore &coreRef, QWidget *parent = nullptr);
    ~PotionsDialog();
private slots:
    void onUseHBtnClicked();
    void onUseAllHBtnClicked();
    void onUseGBtnClicked();
    void onUseAllGBtnClicked();
    void onCloseBtnClicked();
private:
    Ui::PotionsDialog *ui;
    SolsCore &core;
    void refresh();
};
#endif
