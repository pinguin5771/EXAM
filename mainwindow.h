#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "OnlineStore.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void showTable();
    void on_pushButtonAdd_clicked();

private slots:
    void on_pushButtonDel_clicked();

    void on_pushButtonEdit_clicked();

    void on_pushButtonSort_clicked();

    void on_pushButtonSave_clicked();

    void on_pushButtonLoad_clicked();

    void on_pushButtonSearch_clicked();

private:
    Ui::MainWindow *ui;

    OnlineStore* store;
    void addStartOrders();
};
#endif // MAINWINDOW_H
