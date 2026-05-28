#pragma once
#include "Order.h"
#define QTEST

#ifdef QTEST
#include <QDir>
#include <QApplication>
#endif

#include <vector>
#include <algorithm>
#include <fstream>

class OnlineStore
{
private:
	vector<Order*> orders;

public:
	OnlineStore();
	~OnlineStore();
    string type(int i)const;

	void addOrder(Order* order);
	void deleteOrder(int id);
	void findOrder(int id);

    int getNumberOfOrders()const;
    int getId(int i)const;
    Date getDate(int i)const;
    float getSum(int i)const;
    string getEmail(int i)const;
    string getDelivery(int i)const;
    string getStoreAdress(int i)const;
    Time_ getTime(int i)const;
    float getDiscount(int i)const;
    int getNumberOfOrders(int i)const;

    void sortById();
    void sortByType();
    void sortByDate();
    void sortByPrice();
    void sortByEmail();
    void sortByDelivery();
    void sortByStoreAdress();
    void sortByTime();
    void sortByDiscount();
    void sortByNumberOfOrders();

    void saveToFile(string filename) const;
    void loadFromFile(string filename);

	void showAllOrders()const;
};

