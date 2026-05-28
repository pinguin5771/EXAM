#pragma once
#include "Order.h"
class Pickup :
    public Order
{
private:
    string storeAdress;
    Time_ time;
public:
    Pickup();
    Pickup(int id, Date date, float sum, string storeAdress, Time_ time);

    string getStoreAdress()const override;
    Time_ getTime()const override;
    string type()const override;

    string getEmail()const override{return "";};
    string getDelivery()const override{return "";};

    float getDiscount()const override{return 0;};
    int getNumberOfOrders()const override{return 0;};


    void setStoreAdress(string storeAdress);
    void setTime(Time_ time);

    void showInfo()const override;
};

