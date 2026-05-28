#include "DialogSearch.h"
#include "Exceptions.h"
#include "OnlineStore.h"
#include "ui_dialogSearch.h"

DialogSearch::DialogSearch(OnlineStore *store, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogSearch)
{
    ui->setupUi(this);
    this->store = store;
    ui->spinBoxFind->setRange(0, 999999999);
}

DialogSearch::~DialogSearch()
{
    delete ui;
}

void DialogSearch::on_pushButton_clicked()
{
    int id = ui->spinBoxFind->value();
    //перевіряємо чи існує такий ID
    try
    {
        if(id == 0) throw EmptyException();
        int index = -1;
        for(int i = 0; i < store->getNumberOfOrders(); i++)
        {
            if(store->getId(i) == id)
            {
                index = i;
                break;
            }
        }
        if(index != -1)
        {
            QString result;

            result += "ID: " + QString::number(store->getId(index)) + "\n";
            result += "Type: " + QString::fromStdString(store->type(index)) + "\n";
            result += "Date: " + QString::fromStdString(store->getDate(index).toString()) + "\n";
            result += "Sum: " + QString::number(store->getSum(index)) + "\n";

            if (store->type(index) == "OnlineOrder")
            {
                result += "Email: " + QString::fromStdString(store->getEmail(index)) + "\n";
                result += "Delivery: " + QString::fromStdString(store->getDelivery(index)) + "\n";
            }
            else if (store->type(index) == "Pickup")
            {
                result += "Store address: " + QString::fromStdString(store->getStoreAdress(index)) + "\n";
                result += "Time: " + QString::fromStdString(store->getTime(index).toString()) + "\n";
            }
            else if (store->type(index) == "WholesaleOrder")
            {
                result += "Discount: " + QString::number(store->getDiscount(index)) + "\n";
                result += "Number of orders: " + QString::number(store->getNumberOfOrders(index)) + "\n";
            }

            ui->textBrowser->setText(result);
        }
        else
        {
            QMessageBox::warning(this, "Error", "Order with this ID not found!");
        }
    }
    catch(Exceptions& ex)
    {
        QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
    }
}

