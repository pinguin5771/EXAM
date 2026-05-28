#include "Pickup.h"

Pickup::Pickup()
    :Order()
{
    storeAdress = "empty";
    time = { 0,0,0,0 };
}

Pickup::Pickup(int id, Date date, float sum, string storeAdress, Time_ time)
    :Order(id, date, sum)
{
    this->storeAdress = storeAdress;
    this->time = time;
}

string Pickup::getStoreAdress() const
{
    return storeAdress;
}

Time_ Pickup::getTime() const
{
    return time;
}

string Pickup::type() const
{
    return "Pickup";
}

void Pickup::setStoreAdress(string storeAdress)
{
    this->storeAdress = storeAdress;
}

void Pickup::setTime(Time_ time)
{
    this->time = time;
}

void Pickup::showInfo() const
{
    cout << "=============================\n";
    Order::showInfo();
    cout << "Store adress: " << storeAdress << endl;
    cout << "Time: ";
    time.showTime();
    cout << endl;
}
