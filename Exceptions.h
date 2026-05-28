#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <QMessageBox>
using namespace std;


class Exceptions
{
public:
    virtual string showMessage() = 0;
};

class EmptyException
    :public Exceptions
{
public:
    string showMessage() override
    {
        return "ERROR: the field is empty!";
    }
};

class NotValidException
    :public Exceptions
{
public:
    string showMessage() override
    {
        return "ERROR: the value is not valid!";
    }
};


class BadDiscountException
    :public Exceptions
{
public:
    string showMessage() override
    {
        return "ERROR: the value of discount is not valid!";
    }
};
