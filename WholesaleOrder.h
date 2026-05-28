#pragma once
#include "Order.h"
class WholesaleOrder :
    public Order
{
private:
    float discount;
    int numberOfOrders;
public:
    WholesaleOrder();
    WholesaleOrder(int id, Date date, float sum, float discount, int numberOfOrders);

    float getDiscount()const;
    int getNumberOfOrders()const;
    string type()const override;
    Time_ getTime()const override{return {0,0,0};};
    string getEmail()const override{return "";};
    string getDelivery()const override{return "";};
    string getStoreAdress()const override{return "";};

    void setDiscount(float discount);
    void setNumberOfOrders(int numberOfOrders);

    void showInfo()const override;
};

