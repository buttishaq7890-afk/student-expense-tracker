// Income.h
#ifndef INCOME_H
#define INCOME_H

#include "Transaction.h"

using namespace std;

class Income : public Transaction
{
public:
    Income(int i, double a, string d, string c);

    string getType();
    void display();
};

#endif
