#ifndef DIALOGDELETE_H
#define DIALOGDELETE_H

#include <QDialog>
#include "OnlineOrder.h"
#include "OnlineStore.h"

namespace Ui {
class DialogDelete;
}

class DialogDelete : public QDialog
{
    Q_OBJECT

public:
    DialogDelete(OnlineStore* store, QWidget *parent = nullptr);
    ~DialogDelete();

private slots:
    void on_buttonBox_accepted();

private:
    Ui::DialogDelete *ui;
    OnlineStore* store;
};

#endif // DIALOGDELETE_H
