// Expense.h
#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transaction.h"

using namespace std;

class Expense : public Transaction
{
public:
    Expense(int i, double a, string d, string c);

    string getType();
    void display();
};

#endif
