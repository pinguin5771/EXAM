#include "dialogDelete.h"
#include "Exceptions.h"
#include "ui_dialogDelete.h"
#include "OnlineStore.h"
#include "Exceptions.h"
#include <QMessageBox>

DialogDelete::DialogDelete(OnlineStore* store, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogDelete)
{
    ui->setupUi(this);
    this->store = store;
    ui->spinBoxDel->setRange(0, 999999999);
}

DialogDelete::~DialogDelete()
{
    delete ui;
}

void DialogDelete::on_buttonBox_accepted()
{
    int id = ui->spinBoxDel->value();
    //перевіряємо чи існує такий ID, якщо існує видаляємо викликаючи відповідний деструктор необхідного класу завдяки поліморфізму
    try
    {
        if(id == 0) throw EmptyException();
        bool found = false;
        for(int i = 0; i < store->getNumberOfOrders(); i++)
        {
            if(store->getId(i) == id)
            {
                found = true;
                break;
            }
        }
        if(found)
        {
            store->deleteOrder(id);

            QMessageBox::information(this,"Succes","Order deleted successfully!");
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

