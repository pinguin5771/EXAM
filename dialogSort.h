#ifndef DIALOGSORT_H
#define DIALOGSORT_H

#include "OnlineStore.h"
#include <QDialog>

namespace Ui {
class DialogSort;
}

class DialogSort : public QDialog
{
    Q_OBJECT

public:
    explicit DialogSort(OnlineStore* store, QWidget *parent = nullptr);
    ~DialogSort();

private slots:
    void on_buttonBox_accepted();

private:
    Ui::DialogSort *ui;
    OnlineStore *store;
};

#endif // DIALOGSORT_H
