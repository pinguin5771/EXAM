#ifndef DIALOGEDIT_H
#define DIALOGEDIT_H

#include "OnlineStore.h"
#include <QDialog>

namespace Ui {
class DialogEdit;
}

class DialogEdit : public QDialog
{
    Q_OBJECT

public:
    explicit DialogEdit(OnlineStore *store, QWidget *parent = nullptr);
    ~DialogEdit();

private slots:
    void on_pushButton_clicked();

    void on_buttonBox_accepted();

    void on_comboBoxType_currentIndexChanged(int index);

private:
    Ui::DialogEdit *ui;
    OnlineStore* store;
};

#endif // DIALOGEDIT_H
