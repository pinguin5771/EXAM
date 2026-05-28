#include "WholesaleOrder.h"

WholesaleOrder::WholesaleOrder()
    :Order()
{
    discount = 0;
    numberOfOrders = 0;
}

WholesaleOrder::WholesaleOrder(int id, Date date, float sum, float discount, 
    int numberOfOrders)
    :Order(id, date, sum)
{
    this->discount = discount;
    this->numberOfOrders = numberOfOrders;
}

float WholesaleOrder::getDiscount() const
{
    return discount;
}

int WholesaleOrder::getNumberOfOrders() const
{
    return numberOfOrders;
}

string WholesaleOrder::type() const
{
    return "WholesaleOrder";
}

void WholesaleOrder::setDiscount(float discount)
{
    this->discount = discount;
}

void WholesaleOrder::setNumberOfOrders(int numberOfOrders)
{
    this->numberOfOrders = numberOfOrders;
}

void WholesaleOrder::showInfo() const
{
    cout << "=============================\n";
    Order::showInfo();
    cout << "Discount: " << discount << "%" << endl;
    cout << "Number of orders: " << numberOfOrders << endl;
}
