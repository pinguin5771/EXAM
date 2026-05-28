#include "OnlineStore.h"
#include "OnlineOrder.h"
#include "Pickup.h"
#include "WholesaleOrder.h"

OnlineStore::OnlineStore()
{
}

OnlineStore::~OnlineStore()
{
	for (auto order : orders)
		delete order;
}

string OnlineStore::type(int i) const
{
    return orders[i]->type();
}

void OnlineStore::addOrder(Order* order)
{
	orders.push_back(order);
}

void OnlineStore::deleteOrder(int id)
{
    for (auto it = orders.begin(); it != orders.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            delete* it;
            orders.erase(it);
            return;
        }
    }
}

void OnlineStore::findOrder(int id)
{
    for (auto it : orders)
    {
        if (it->getId() == id)
        {
            it->showInfo();
            return;
        }
    }
    cout << "Order not found\n";
}

int OnlineStore::getNumberOfOrders() const
{
    return orders.size();
}

int OnlineStore::getId(int i) const
{
    return orders[i]->getId();
}

Date OnlineStore::getDate(int i) const
{
    return orders[i]->getDate();
}

float OnlineStore::getSum(int i) const
{
    return orders[i]->getSum();
}

string OnlineStore::getEmail(int i) const
{
    return orders[i]->getEmail();
}

string OnlineStore::getDelivery(int i) const
{
    return orders[i]->getDelivery();
}

string OnlineStore::getStoreAdress(int i) const
{
    return orders[i]->getStoreAdress();
}

Time_ OnlineStore::getTime(int i) const
{
    return orders[i]->getTime();
}

float OnlineStore::getDiscount(int i) const
{
    return orders[i]->getDiscount();
}

int OnlineStore::getNumberOfOrders(int i) const
{
    return orders[i]->getNumberOfOrders();
}

void OnlineStore::sortById()
{
    sort(orders.begin(), orders.end(), [](Order* a, Order* b)
              {return a->getId() < b->getId();});
}

void OnlineStore::sortByType()
{
    sort(orders.begin(), orders.end(), [](Order* a, Order* b)
              {return a->type() < b->type();});
}

void OnlineStore::sortByDate()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getDate() < b->getDate();});
}

void OnlineStore::sortByPrice()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getSum() < b->getSum();});
}

void OnlineStore::sortByEmail()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getEmail() < b->getEmail();});
}

void OnlineStore::sortByDelivery()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getDelivery() < b->getDelivery();});
}

void OnlineStore::sortByStoreAdress()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getStoreAdress() < b->getStoreAdress();});
}

void OnlineStore::sortByTime()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getTime() < b->getTime();});
}

void OnlineStore::sortByDiscount()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getDiscount() < b->getDiscount();});
}

void OnlineStore::sortByNumberOfOrders()
{
    sort(orders.begin(), orders.end(),[](Order* a, Order* b)
              {return a->getNumberOfOrders() < b->getNumberOfOrders();});
}

void OnlineStore::saveToFile(string filename) const
{
    ofstream file(filename);

    if(!file.is_open())
        return;

    for(int i = 0; i<orders.size(); i++)
    {
        file<<orders[i]->type()<<endl;

        file << orders[i]->getId() << endl;

        file << orders[i]->getDate().getDay() << " "
             << orders[i]->getDate().getMonth() << " "
             << orders[i]->getDate().getYear() << endl;

        file << orders[i]->getSum() << endl;

        if(orders[i]->type() == "OnlineOrder")
        {
            file << orders[i]->getEmail() << endl;
            file << orders[i]->getDelivery() << endl;
        }

        else if(orders[i]->type() == "Pickup")
        {
            file << orders[i]->getStoreAdress() << endl;

            file << orders[i]->getTime().getHour() << " "
                 << orders[i]->getTime().getMinutes() << " "
                 << orders[i]->getTime().getSeconds() << endl;
        }

        else if(orders[i]->type() == "WholesaleOrder")
        {
            file << orders[i]->getDiscount() << endl;
            file << orders[i]->getNumberOfOrders() << endl;
        }
    }
    file.close();
}

void OnlineStore::loadFromFile(string filename)
{
    ifstream file(filename);

    if(!file.is_open())
        return;

    for(auto order : orders)
        delete order;

    orders.clear();

    string type;

    while(getline(file, type))
    {
        int id;
        int day, month, year;
        float sum;

        file >> id;
        file >> day >> month >> year;
        file >> sum;

        file.ignore();

        Date date(year, month, day);

        if(type == "OnlineOrder")
        {
            string email;
            string delivery;

            getline(file, email);
            getline(file, delivery);

            orders.push_back(new OnlineOrder(id, date, sum, email, delivery));
        }

        else if(type == "Pickup")
        {
            string adress;

            getline(file, adress);

            int h, m, s;

            file >> h >> m >> s;
            file.ignore();

            Time_ time(h, m, s, true);

            orders.push_back(new Pickup(id, date, sum, adress, time));
        }

        else if(type == "WholesaleOrder")
        {
            float discount;
            int number;

            file >> discount;
            file >> number;
            file.ignore();

            orders.push_back(new WholesaleOrder(id, date, sum, discount, number));
        }
    }

    file.close();
}

void OnlineStore::showAllOrders() const
{
    cout << "=============================\n";
    cout << "Online store\n";
    for (auto it : orders)
        it->showInfo();
}
