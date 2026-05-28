#pragma once
#include "Date.h"
#include "Time.h"
#include <iostream>
using namespace std;

class Order
{
protected:
	int id;
	Date date;
	float sum;
	static int totalOrdersCount;
public:
	Order();
	Order(int id, Date date, float sum);
	virtual ~Order();

	int getId()const;
	Date getDate()const;
	float getSum()const;
    virtual string type()const = 0;
	static int getTotalOrdersCount();
    virtual string getEmail()const = 0;
    virtual string getDelivery()const = 0;
    virtual Time_ getTime()const = 0;
    virtual string getStoreAdress()const = 0;
    virtual float getDiscount()const = 0;
    virtual int getNumberOfOrders()const = 0;

	void setId(int id);
	void setDate(Date date);
	void setSum(float sum);
    static void setTotalOrdersCount(int totalOrdersCount);

	virtual void showInfo()const;
};

