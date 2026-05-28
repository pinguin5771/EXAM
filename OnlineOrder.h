#pragma once
#include "Order.h"
class OnlineOrder :
    public Order
{
private:
    string email;
    string delivery;
public:
    OnlineOrder();
    OnlineOrder(int id, Date date, float sum, string email, string delivery);

    string getEmail()const override;
    string getDelivery()const override;
    string type()const override;
    Time_ getTime()const override{return {0,0,0};};
    string getStoreAdress()const override{return "";};
    float getDiscount()const override{return 0;};
    int getNumberOfOrders()const override{return 0;};

    void setEmail(string email);
    void setDelivery(string delivery);

    void showInfo()const override;
};

