#ifndef DIALOGSEARCH_H
#define DIALOGSEARCH_H

#include "OnlineStore.h"
#include <QDialog>
#include <qabstractbutton.h>

namespace Ui {
class DialogSearch;
}

class DialogSearch : public QDialog
{
    Q_OBJECT

public:
    explicit DialogSearch(OnlineStore* store, QWidget *parent = nullptr);
    ~DialogSearch();

private slots:
    void on_pushButton_clicked();

private:
    Ui::DialogSearch *ui;
    OnlineStore* store;
};

#endif // DIALOGSEARCH_H
