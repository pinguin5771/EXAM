#include "OnlineOrder.h"

OnlineOrder::OnlineOrder()
    :Order()
{
    email = "empty";
    delivery = "empty";
}

OnlineOrder::OnlineOrder(int id, Date date, float sum, string email, string delivery)
    :Order(id, date, sum)
{
    this->email = email;
    this->delivery = delivery;
}

string OnlineOrder::getEmail() const
{
    return email;
}

string OnlineOrder::getDelivery() const
{
    return delivery;
}

string OnlineOrder::type() const
{
    return "OnlineOrder";
}

void OnlineOrder::setEmail(string email)
{
    this->email = email;
}

void OnlineOrder::setDelivery(string delivery)
{
    this->delivery = delivery;
}

void OnlineOrder::showInfo() const
{
    cout << "=============================\n";
    Order::showInfo();
    cout << "Email: " << email << endl;
    cout << "Delivery: " << delivery << endl;
}
