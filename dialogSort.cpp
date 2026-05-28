#include "DialogSort.h"
#include "OnlineStore.h"
#include "ui_dialogSort.h"

DialogSort::DialogSort(OnlineStore *store, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogSort)
{
    ui->setupUi(this);
    this->store = store;
}

DialogSort::~DialogSort()
{
    delete ui;
}

void DialogSort::on_buttonBox_accepted()
{
    //викликаємо відповідні до вибору функції сортування вмісту таблиці
    if(ui->radioButtonID->isChecked()) store->sortById();
    else if(ui->radioButtonType->isChecked()) store->sortByType();
    else if(ui->radioButtonDate->isChecked()) store->sortByDate();
    else if(ui->radioButtonPrice->isChecked()) store->sortByPrice();
    else if(ui->radioButtonEmail->isChecked()) store->sortByEmail();
    else if(ui->radioButtonDelivery->isChecked()) store->sortByDelivery();
    else if(ui->radioButtonStoreAdress->isChecked()) store->sortByStoreAdress();
    else if(ui->radioButtonTime->isChecked()) store->sortByTime();
    else if(ui->radioButtonDiscount->isChecked()) store->sortByDiscount();
    else if(ui->radioButtonNumberOfOrders->isChecked()) store->sortByNumberOfOrders();
}

