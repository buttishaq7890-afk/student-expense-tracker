// Transaction.h
#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

using namespace std;

class Transaction
{
protected:
    int id;
    double amount;
    string date, category;

public:
    Transaction(int i, double a, string d, string c);
    virtual ~Transaction();

    virtual string getType() = 0;
    virtual void display() = 0;

    int getId();
    double getAmount();
    string getDate();
    string getCategory();

    void setAmount(double a);
    void setDate(string d);
    void setCategory(string c);
};

#endif
