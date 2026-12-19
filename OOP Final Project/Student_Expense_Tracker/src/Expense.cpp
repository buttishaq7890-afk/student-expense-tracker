// Expense.cpp
#include "../include/Expense.h"
#include <iostream>
using namespace std;

Expense::Expense(int i, double a, string d, string c) : Transaction(i, a, d, c) {}

string Expense::getType() { return "Expense"; }

void Expense::display()
{
    cout << "[" << id << "] EXPENSE | " << date << " | " << category << " | -Rs " << amount << endl;
}
