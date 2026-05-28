#ifndef DIALOGADD_H
#define DIALOGADD_H


#include <QDialog>
#include "OnlineStore.h"
#include "ui_dialogAdd.h"

class AddOrderDialog : public QDialog
{
    Q_OBJECT

public:
    AddOrderDialog(OnlineStore *store, QWidget *parent = nullptr);
private slots:
    void on_radioButtonOnline_toggled(bool checked);

    void on_radioButtonPickup_toggled(bool checked);

    void on_radioButtonWholesale_toggled(bool checked);

    void on_buttonBox_accepted();

private:
    Ui::dialogAdd *ui;
    OnlineStore *store;
};
#endif // DIALOGADD_H