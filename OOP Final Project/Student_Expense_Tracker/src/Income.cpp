// Income.cpp
#include "../include/Income.h"
#include <iostream>
using namespace std;

Income::Income(int i, double a, string d, string c) : Transaction(i, a, d, c) {}

string Income::getType() { return "Income"; }

void Income::display()
{
    cout << "[" << id << "] INCOME  | " << date << " | " << category << " | +Rs " << amount << endl;
}
