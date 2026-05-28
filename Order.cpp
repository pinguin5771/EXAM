#include "Order.h"

Order::Order()
{
    id = 0;
    date = { 0,0,0 };
    sum = 0;
}

Order::Order(int id, Date date, float sum)
{
    this->id = id;
    this->date = date;
    this->sum = sum;
}

Order::~Order()
{
}

int Order::getId() const
{
    return id;
}

Date Order::getDate() const
{
    return date;
}

float Order::getSum() const
{
    return sum;
}

string Order::type() const
{
}

int Order::getTotalOrdersCount()
{
    return totalOrdersCount;
}

void Order::setId(int id)
{
    this->id = id;
}

void Order::setDate(Date date)
{
    this->date = date;
}

void Order::setSum(float sum)
{
    this->sum = sum;
}

void Order::setTotalOrdersCount(int totalOrdersCount)
{
    Order::totalOrdersCount = totalOrdersCount;
}

void Order::showInfo() const
{
    cout << "ID: " << id << endl;
    cout << "Date: ";
    date.showDate();
    cout << endl;
    cout << "Price: " << sum << endl;
}

int Order::totalOrdersCount = 0;
