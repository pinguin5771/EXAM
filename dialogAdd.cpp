#include "DialogAdd.h"
#include "Order.h"
#include "OnlineOrder.h"
#include "Pickup.h"
#include "WholesaleOrder.h"
#include "OnlineStore.h"
#include "Exceptions.h"
#include <QIntValidator>
#include <QDoubleValidator>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QMessageBox>


AddOrderDialog::AddOrderDialog(OnlineStore *store, QWidget *parent)
    : QDialog(parent), ui(new Ui::dialogAdd), store(store)
{
    //встановлюємо ID незмінним і наступним від нашої статичної змінної
    ui->setupUi(this);
    ui->lineEditId->setText(QString::number(Order::getTotalOrdersCount() + 1));

    //встановлюємо валідатори на необхідні поля щоб неможливо було записати в них некоректні дані
    //також в залежності від типу замовлення вмикаємо і вимикаємо необхідні поля
    ui->lineEditPrice->setValidator(new QIntValidator(0, 999999999, this));
    ui->lineEditDiscount->setValidator(new QDoubleValidator(0.1, 99.99, 2,this));
    ui->lineEditNumberOfOrders->setValidator(new QIntValidator(1, 99999999, this));
    ui->lineEditStoreAdress->setEnabled(false);
    ui->timeEdit->setEnabled(false);
    ui->lineEditDiscount->setEnabled(false);
    ui->lineEditNumberOfOrders->setEnabled(false);

    QRegularExpression emailRegex(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");

    ui->lineEditEmail->setValidator(new QRegularExpressionValidator(emailRegex, this));

    QRegularExpression regexDiscount("^(100|[0-9]{1,2})$");

    ui->lineEditDiscount->setValidator(new QRegularExpressionValidator(regexDiscount, this));
}
void AddOrderDialog::on_radioButtonOnline_toggled(bool checked)
{
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->setCurrentSection(QDateTimeEdit::DaySection);
    ui->lineEditPrice->clear();
    ui->lineEditEmail->clear();
    ui->lineEditDelivery->clear();
    ui->lineEditStoreAdress->clear();
    ui->timeEdit->setTime(QTime(0,0,0));
    ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);
    ui->lineEditDiscount->clear();
    ui->lineEditNumberOfOrders->clear();

    ui->lineEditStoreAdress->setEnabled(!checked);
    ui->timeEdit->setEnabled(!checked);
    ui->lineEditDiscount->setEnabled(!checked);
    ui->lineEditNumberOfOrders->setEnabled(!checked);
}
void AddOrderDialog::on_radioButtonPickup_toggled(bool checked)
{
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->setCurrentSection(QDateTimeEdit::DaySection);
    ui->lineEditPrice->clear();
    ui->lineEditEmail->clear();
    ui->lineEditDelivery->clear();
    ui->lineEditStoreAdress->clear();
    ui->timeEdit->setTime(QTime(0,0,0));
    ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);
    ui->lineEditDiscount->clear();
    ui->lineEditNumberOfOrders->clear();

    ui->lineEditEmail->setEnabled(!checked);
    ui->lineEditDelivery->setEnabled(!checked);
    ui->lineEditDiscount->setEnabled(!checked);
    ui->lineEditNumberOfOrders->setEnabled(!checked);
}

void AddOrderDialog::on_radioButtonWholesale_toggled(bool checked)
{
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->setCurrentSection(QDateTimeEdit::DaySection);
    ui->lineEditPrice->clear();
    ui->lineEditEmail->clear();
    ui->lineEditDelivery->clear();
    ui->lineEditStoreAdress->clear();
    ui->timeEdit->setTime(QTime(0,0,0));
    ui->timeEdit->setCurrentSection(QDateTimeEdit::HourSection);
    ui->lineEditDiscount->clear();
    ui->lineEditNumberOfOrders->clear();

    ui->lineEditEmail->setEnabled(!checked);
    ui->lineEditDelivery->setEnabled(!checked);
    ui->lineEditStoreAdress->setEnabled(!checked);
    ui->timeEdit->setEnabled(!checked);
}


void AddOrderDialog::on_buttonBox_accepted()
{
    //якщо вибрали замовлення онлайн
    if (ui->radioButtonOnline->isChecked())
    {
        //створюємо необхідні для такого типу замовлення змінні, перевіряємо їх на коректність даних використовуючи
        //виняткові ситуації, записуємо в них значення з полів і викликаємо конструктор необхідного типу даних завдяки поліморфізму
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

            store->addOrder(new OnlineOrder(id, date, price, email, delivery));
            Order::setTotalOrdersCount(Order::getTotalOrdersCount()+1);
            QMessageBox::information(this, "Info", "New order is added!");
            //MainWindow::showTable();
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }

    else if (ui->radioButtonPickup->isChecked()) //Самовивіз
    {
        //створюємо необхідні для такого типу замовлення змінні, перевіряємо їх на коректність даних використовуючи
        //виняткові ситуації, записуємо в них значення з полів і викликаємо конструктор необхідного типу даних завдяки поліморфізму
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

            store->addOrder(new Pickup(id, date, price, storeAdress, time));
            Order::setTotalOrdersCount(Order::getTotalOrdersCount()+1);
            QMessageBox::information(this, "Info", "New order is added!");
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }

    else if (ui->radioButtonWholesale->isChecked()) //Оптове замовлення
    {
        //створюємо необхідні для такого типу замовлення змінні, перевіряємо їх на коректність даних використовуючи
        //виняткові ситуації, записуємо в них значення з полів і викликаємо конструктор необхідного типу даних завдяки поліморфізму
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

            store->addOrder(new WholesaleOrder(id, date, price, discount, numberOfOrders));
            Order::setTotalOrdersCount(Order::getTotalOrdersCount()+1);
            QMessageBox::information(this, "Info", "New order is added!");
            //MainWindow::showTable();
        }
        catch(Exceptions& ex)
        {
            QMessageBox::warning(this, "Error", QString::fromStdString(ex.showMessage()));
        }
    }

}

