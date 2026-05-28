#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "OnlineOrder.h"
#include "Pickup.h"
#include "WholesaleOrder.h"
#include "dialogAdd.h"
#include "dialogDelete.h"
#include "dialogEdit.h"
#include "dialogSearch.h"
#include "dialogSort.h"

#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    store = new OnlineStore();
    addStartOrders();
    showTable();

   connect(ui->pushButtonAdd, &QPushButton::clicked, this, &MainWindow::on_pushButtonAdd_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete store;
}

void MainWindow::showTable()
{
    //малюємо таблицю із замовлень
    ui->tableWidget->setRowCount(store->getNumberOfOrders());
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    ui->tableWidget->setStyleSheet(R"(
    QTableWidget {
        gridline-color: black;
    }

    QHeaderView::section {
        border-right: 1px solid black;
        border-bottom: 1px solid black;
        background: #f0f0f0;
    }
    )");

    for(int i =0; i< store->getNumberOfOrders(); i++){
        //Створюємо клітинки для поточного рядку
        QTableWidgetItem* itemID= new QTableWidgetItem();
        QTableWidgetItem* itemTYPE= new QTableWidgetItem();
        QTableWidgetItem* itemDATE= new QTableWidgetItem();
        QTableWidgetItem* itemPRICE= new QTableWidgetItem();
        QTableWidgetItem* itemEMAIL= new QTableWidgetItem();
        QTableWidgetItem* itemDELIVERY= new QTableWidgetItem();
        QTableWidgetItem* itemSTORE_ADRESS= new QTableWidgetItem();
        QTableWidgetItem* itemTIME= new QTableWidgetItem();
        QTableWidgetItem* itemDISCOUNT= new QTableWidgetItem();
        QTableWidgetItem* itemNUMBER_OF_ORDERS= new QTableWidgetItem();


        //Вносимо дані в необхідні клітинки
        //в залежності від типу замовлення вмикаємо і вимикаємо необхідні поля (ставимо '-' в таблиці)
        //конвертуємо типи даних
        if(store->type(i) == "Pickup")
        {
            Date tmp;
            Time_ t;
            tmp = store->getDate(i);
            t = store->getTime(i);
            itemID->setText(QString::number(store->getId(i)));
            itemTYPE->setText(QString::fromStdString(store->type(i)));
            itemDATE->setText(QString::fromStdString(tmp.toString()));
            itemPRICE->setText(QString::number(store->getSum(i)));
            itemEMAIL->setText("-");
            itemDELIVERY->setText("-");
            itemSTORE_ADRESS->setText(QString::fromStdString(store->getStoreAdress(i)));
            itemTIME->setText(QString::fromStdString(t.toString()));
            itemDISCOUNT->setText("-");
            itemNUMBER_OF_ORDERS->setText("-");

            //Привʼязуєто клітинки до поточного рядку таблиці
            ui->tableWidget->setItem(i, 0, itemID);
            ui->tableWidget->setItem(i, 1, itemTYPE);
            ui->tableWidget->setItem(i, 2, itemDATE);
            ui->tableWidget->setItem(i, 3, itemPRICE);
            ui->tableWidget->setItem(i, 4, itemEMAIL);
            ui->tableWidget->setItem(i, 5, itemDELIVERY);
            ui->tableWidget->setItem(i, 6, itemSTORE_ADRESS);
            ui->tableWidget->setItem(i, 7, itemTIME);
            ui->tableWidget->setItem(i, 8, itemDISCOUNT);
            ui->tableWidget->setItem(i, 9, itemNUMBER_OF_ORDERS);
        }
        if(store->type(i) == "OnlineOrder")
        {
            Date tmp;
            tmp = store->getDate(i);
            itemID->setText(QString::number(store->getId(i)));
            itemTYPE->setText(QString::fromStdString(store->type(i)));
            itemDATE->setText(QString::fromStdString(tmp.toString()));
            itemPRICE->setText(QString::number(store->getSum(i)));
            itemEMAIL->setText(QString::fromStdString(store->getEmail(i)));
            itemDELIVERY->setText(QString::fromStdString(store->getDelivery(i)));
            itemSTORE_ADRESS->setText("-");
            itemTIME->setText("-");
            itemDISCOUNT->setText("-");
            itemNUMBER_OF_ORDERS->setText("-");

            //Привʼязуєто клітинки до поточного рядку таблиці
            ui->tableWidget->setItem(i, 0, itemID);
            ui->tableWidget->setItem(i, 1, itemTYPE);
            ui->tableWidget->setItem(i, 2, itemDATE);
            ui->tableWidget->setItem(i, 3, itemPRICE);
            ui->tableWidget->setItem(i, 4, itemEMAIL);
            ui->tableWidget->setItem(i, 5, itemDELIVERY);
            ui->tableWidget->setItem(i, 6, itemSTORE_ADRESS);
            ui->tableWidget->setItem(i, 7, itemTIME);
            ui->tableWidget->setItem(i, 8, itemDISCOUNT);
            ui->tableWidget->setItem(i, 9, itemNUMBER_OF_ORDERS);
        }
        if(store->type(i) == "WholesaleOrder")
        {
            Date tmp;
            tmp = store->getDate(i);
            itemID->setText(QString::number(store->getId(i)));
            itemTYPE->setText(QString::fromStdString(store->type(i)));
            itemDATE->setText(QString::fromStdString(tmp.toString()));
            itemPRICE->setText(QString::number(store->getSum(i)));
            itemEMAIL->setText("-");
            itemDELIVERY->setText("-");
            itemSTORE_ADRESS->setText("-");
            itemTIME->setText("-");
            itemDISCOUNT->setText(QString::number(store->getDiscount(i)));
            itemNUMBER_OF_ORDERS->setText(QString::number(store->getNumberOfOrders(i)));

            //Привʼязуєто клітинки до поточного рядку таблиці
            ui->tableWidget->setItem(i, 0, itemID);
            ui->tableWidget->setItem(i, 1, itemTYPE);
            ui->tableWidget->setItem(i, 2, itemDATE);
            ui->tableWidget->setItem(i, 3, itemPRICE);
            ui->tableWidget->setItem(i, 4, itemEMAIL);
            ui->tableWidget->setItem(i, 5, itemDELIVERY);
            ui->tableWidget->setItem(i, 6, itemSTORE_ADRESS);
            ui->tableWidget->setItem(i, 7, itemTIME);
            ui->tableWidget->setItem(i, 8, itemDISCOUNT);
            ui->tableWidget->setItem(i, 9, itemNUMBER_OF_ORDERS);
        }
    }
    //використовуємо статичну змінну для обчислення останнього ID (беремо максимальний)
    if(store->getNumberOfOrders() > 0)
    {
        int max = store->getId(0);
        for(int i = 0; i < store->getNumberOfOrders(); i++)
            if(store->getId(i) > max) max = store->getId(i);
        Order::setTotalOrdersCount(max);
    }
    else Order::setTotalOrdersCount(0);
    ui->lcdNumber->display(Order::getTotalOrdersCount());

}

//додаємо початкові замовлення
void MainWindow::addStartOrders()
{
    store->addOrder(new OnlineOrder(10001, Date(2025, 5, 1), 1200, "user1@gmail.com", "Nova Poshta"));
    store->addOrder(new Pickup(10002, Date(2025, 5, 2), 800, "Kyiv Store", Time_(10, 30, 0)));
    store->addOrder(new WholesaleOrder(10003, Date(2025, 5, 3), 15000, 10, 100));
    store->addOrder(new OnlineOrder(10004, Date(2025, 5, 4), 2000, "user2@gmail.com", "Courier"));
    store->addOrder(new Pickup(10005, Date(2025, 5, 5), 900, "Lviv Store", Time_(12, 0, 0)));
    store->addOrder(new WholesaleOrder(10006, Date(2025, 5, 6), 30000, 20, 250));
    store->addOrder(new OnlineOrder(10007, Date(2025, 5, 7), 4500, "user3@gmail.com", "UkrPoshta"));
    store->addOrder(new Pickup(10008, Date(2025, 5, 8), 700, "Odessa Store", Time_(16, 45, 0)));
    store->addOrder(new WholesaleOrder(10009, Date(2025, 5, 9), 50000, 25, 500));
    store->addOrder(new OnlineOrder(10010, Date(2025, 5, 10), 1800, "user4@gmail.com", "Meest"));
}

void MainWindow::on_pushButtonAdd_clicked()
{
    AddOrderDialog dialogAdd(store, this);
    dialogAdd.exec();
    showTable();
}
void MainWindow::on_pushButtonDel_clicked()
{
    DialogDelete dialog(store, this);
    dialog.exec();
    showTable();
}


void MainWindow::on_pushButtonEdit_clicked()
{
    DialogEdit dialogEdit(store, this);
    dialogEdit.exec();
    showTable();
}


void MainWindow::on_pushButtonSort_clicked()
{
    DialogSort dialogSort(store, this);
    dialogSort.exec();
    showTable();
}


void MainWindow::on_pushButtonSave_clicked()
{
    QString filename = QFileDialog::getSaveFileName(this, "Save file", "","Text files (*.txt)");

    if(filename.isEmpty())
        return;

    store->saveToFile(filename.toStdString());

    QMessageBox::information(this, "Info", "Data saved!");
}


void MainWindow::on_pushButtonLoad_clicked()
{
    QString filename = QFileDialog::getOpenFileName(this, "Open file", "", "Text files (*.txt)");

    if(filename.isEmpty())
        return;

    store->loadFromFile(filename.toStdString());

    QMessageBox::information(this, "Info", "Data loaded!");

    showTable();
}


void MainWindow::on_pushButtonSearch_clicked()
{
    DialogSearch dialogSearch(store, this);
    dialogSearch.exec();
    showTable();
}

