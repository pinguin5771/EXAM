#include "dialogEdit.h"
#include "Pickup.h"
#include "WholesaleOrder.h"
#include "ui_dialogEdit.h"
#include "Exceptions.h"
#include "OnlineOrder.h"
#include "Date.h"

DialogEdit::DialogEdit(OnlineStore* store, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogEdit)
{
    ui->setupUi(this);
    this->store = store;

    ui->groupBox->hide();

    ui->lineEditPrice->setValidator(new QIntValidator(0, 999999999, this));
    ui->lineEditDiscount->setValidator(new QDoubleValidator(0.1, 99.99, 2,this));
    ui->lineEditNumberOfOrders->setValidator(new QIntValidator(1, 99999999, this));

    QRegularExpression emailRegex(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");

    ui->lineEditEmail->setValidator(new QRegularExpressionValidator(emailRegex, this));

    QRegularExpression regexDiscount("^(100|[0-9]{1,2})$");

    ui->lineEditDiscount->setValidator(new QRegularExpressionValidator(regexDiscount, this));

    ui->spinBoxEdit->setRange(0, 999999999);
}

DialogEdit::~DialogEdit()
{
    delete ui;
}

void DialogEdit::on_pushButton_clicked()
{
    //перевіряємо чи існує даний ID, якщо існує то визначаємо його тип даних
    //і в залежності від останнього формуємо доступні поля і вписуємо в них відповідну інформацію
    int id = ui->spinBoxEdit->value();
    try
    {
        if(id == 0) throw EmptyException();
        int found = -1;
        for(int i = 0; i < store->getNumberOfOrders(); i++)
        {
            if(store->getId(i) == id)
            {
                found = i;
                break;
            }
        }
        if(found != -1)
        {
            if(store->type(found) == "OnlineOrder")
            {
                ui->groupBox->show();
                ui->lineEditId->setText(QString::number(id));
                ui->comboBoxType->setCurrentIndex(0);

                ui->dateEdit->setDate(QDate(store->getDate(found).getYear(),
                                            store->getDate(found).getMonth(),
                                            store->getDate(found).getDay()));
                ui->lineEditPrice->setText(QString::number(store->getSum(found)));


                ui->lineEditEmail->setText(QString::fromStdString(store->getEmail(found)));
                ui->lineEditDelivery->setText(QString::fromStdString(store->getDelivery(found)));


                ui->lineEditStoreAdress->clear();
                ui->timeEdit->setTime(QTime(0,0,0));
                ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);
                ui->lineEditDiscount->clear();
                ui->lineEditNumberOfOrders->clear();

                ui->lineEditStoreAdress->setEnabled(!Qt::Checked);
                ui->timeEdit->setEnabled(!Qt::Checked);
                ui->lineEditDiscount->setEnabled(!Qt::Checked);
                ui->lineEditNumberOfOrders->setEnabled(!Qt::Checked);
            }

            else if(store->type(found) == "Pickup")
            {
                ui->groupBox->show();
                ui->lineEditId->setText(QString::number(id));
                ui->comboBoxType->setCurrentIndex(1);

                ui->dateEdit->setDate(QDate(store->getDate(found).getYear(),
                                            store->getDate(found).getMonth(),
                                            store->getDate(found).getDay()));
                ui->lineEditPrice->setText(QString::number(store->getSum(found)));

                ui->lineEditStoreAdress->setText(QString::fromStdString(
                    store->getStoreAdress(found)));
                ui->timeEdit->setTime(QTime(store->getTime(found).getHour(),
                                            store->getTime(found).getMinutes(),
                                            store->getTime(found).getSeconds()));

                ui->lineEditEmail->clear();
                ui->lineEditDelivery->clear();
                ui->lineEditDiscount->clear();
                ui->lineEditNumberOfOrders->clear();

                ui->lineEditEmail->setEnabled(!Qt::Checked);
                ui->lineEditDelivery->setEnabled(!Qt::Checked);
                ui->lineEditDiscount->setEnabled(!Qt::Checked);
                ui->lineEditNumberOfOrders->setEnabled(!Qt::Checked);
            }

            else if(store->type(found) == "WholesaleOrder")
            {
                ui->groupBox->show();
                ui->lineEditId->setText(QString::number(id));
                ui->comboBoxType->setCurrentIndex(2);

                ui->dateEdit->setDate(QDate(store->getDate(found).getYear(),
                                            store->getDate(found).getMonth(),
                                            store->getDate(found).getDay()));
                ui->lineEditPrice->setText(QString::number(store->getSum(found)));

                ui->lineEditDiscount->setText(QString::number(store->getDiscount(found)));
                ui->lineEditNumberOfOrders->setText(QString::number(store->getNumberOfOrders(found)));


                ui->lineEditEmail->clear();
                ui->lineEditDelivery->clear();
                ui->lineEditStoreAdress->clear();
                ui->timeEdit->setTime(QTime(0,0,0));
                ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);

                ui->lineEditEmail->setEnabled(!Qt::Checked);
                ui->lineEditDelivery->setEnabled(!Qt::Checked);
                ui->lineEditStoreAdress->setEnabled(!Qt::Checked);
                ui->timeEdit->setEnabled(!Qt::Checked);
            }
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


void DialogEdit::on_buttonBox_accepted()
{
    //якщо введені користувачем дані коректні, то видаляємо попереднє замовлення і під цим же номером формуємо нове
    if(ui->comboBoxType->currentIndex() == 0)   //Online order
    {
        string email, delivery;
        float price;
        int id = ui->lineEditId->text().toInt();

        Date date(ui->dateEdit->date().year(), ui->dateEdit->date().month(),
                  ui->dateEdit->date().day());
        try
        {
            if(ui->lineEditPrice->text().toFloat()<=0)
                throw NotValidException();
            else
                price = ui->lineEditPrice->text().toFloat();

            if(ui->lineEditEmail->text().isEmpty())
                throw EmptyException();
            else
                email = ui->lineEditEmail->text().toStdString();

            if(ui->lineEditDelivery->text().isEmpty())
                throw EmptyException();
            else
                delivery = ui->lineEditDelivery->text().toStdString();

            store->deleteOrder(id);
            store->addOrder(new OnlineOrder(id, date, price, email, delivery));
            QMessageBox::information(this, "Info", "Order has been edited!");
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }
    else if(ui->comboBoxType->currentIndex() == 1) //Pickup order
    {
        string storeAdress;
        float price;
        int id = ui->lineEditId->text().toInt();
        Date date(ui->dateEdit->date().year(), ui->dateEdit->date().month(),
                  ui->dateEdit->date().day());
        QTime tmp = ui->timeEdit->time();
        Time_ time(tmp.hour(), tmp.minute(), tmp.second(), true);

        try
        {
            if(ui->lineEditPrice->text().toFloat()<=0)
                throw NotValidException();
            else
                price = ui->lineEditPrice->text().toFloat();

            if(ui->lineEditStoreAdress->text().isEmpty())
                throw EmptyException();
            else
                storeAdress = ui->lineEditStoreAdress->text().toStdString();

            store->deleteOrder(id);
            store->addOrder(new Pickup(id, date, price, storeAdress, time));

            QMessageBox::information(this, "Info", "Order has been edited!");
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }

    else if(ui->comboBoxType->currentIndex() == 2) //Wholesale order
    {
        int numberOfOrders;
        float price, discount;
        int id = ui->lineEditId->text().toInt();
        Date date(ui->dateEdit->date().year(), ui->dateEdit->date().month(),
                  ui->dateEdit->date().day());
        try
        {
            if(ui->lineEditPrice->text().toFloat()<=0)
                throw NotValidException();
            else
                price = ui->lineEditPrice->text().toFloat();

            if(ui->lineEditDiscount->text().isEmpty())
                throw EmptyException();
            else if(ui->lineEditDiscount->text().toFloat() < 0 || ui->lineEditDiscount->text().toFloat() > 100)
                throw BadDiscountException();
            else
                discount = ui->lineEditDiscount->text().toFloat();

            if(ui->lineEditNumberOfOrders->text().isEmpty())
                throw EmptyException();
            else
                numberOfOrders = ui->lineEditNumberOfOrders->text().toInt();

            store->deleteOrder(id);
            store->addOrder(new WholesaleOrder(id, date, price, discount, numberOfOrders));
            QMessageBox::information(this, "Info", "Order has been edited!");
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }
}


void DialogEdit::on_comboBoxType_currentIndexChanged(int index)
{
    //формування коректних полів онлайн при зміні типу замовлення в ComboBox
    if(index == 0) // Online order
    {
        ui->lineEditEmail->setEnabled(true);
        ui->lineEditDelivery->setEnabled(true);

        ui->lineEditStoreAdress->clear();
        ui->timeEdit->setTime(QTime(0,0,0));
        ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);
        ui->lineEditDiscount->clear();
        ui->lineEditNumberOfOrders->clear();

        ui->lineEditStoreAdress->setEnabled(!Qt::Checked);
        ui->timeEdit->setEnabled(!Qt::Checked);
        ui->lineEditDiscount->setEnabled(!Qt::Checked);
        ui->lineEditNumberOfOrders->setEnabled(!Qt::Checked);
    }

    else if(index == 1) //Pickup
    {
        ui->lineEditStoreAdress->setEnabled(true);
        ui->timeEdit->setEnabled(true);

        ui->lineEditEmail->clear();
        ui->lineEditDelivery->clear();
        ui->lineEditDiscount->clear();
        ui->lineEditNumberOfOrders->clear();

        ui->lineEditEmail->setEnabled(!Qt::Checked);
        ui->lineEditDelivery->setEnabled(!Qt::Checked);
        ui->lineEditDiscount->setEnabled(!Qt::Checked);
        ui->lineEditNumberOfOrders->setEnabled(!Qt::Checked);
    }

    else if(index == 2) //Wholesale
    {
        ui->lineEditDiscount->setEnabled(true);
        ui->lineEditNumberOfOrders->setEnabled(true);

        ui->lineEditEmail->clear();
        ui->lineEditDelivery->clear();
        ui->lineEditStoreAdress->clear();
        ui->timeEdit->setTime(QTime(0,0,0));
        ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);

        ui->lineEditEmail->setEnabled(!Qt::Checked);
        ui->lineEditDelivery->setEnabled(!Qt::Checked);
        ui->lineEditStoreAdress->setEnabled(!Qt::Checked);
        ui->timeEdit->setEnabled(!Qt::Checked);
    }
}

