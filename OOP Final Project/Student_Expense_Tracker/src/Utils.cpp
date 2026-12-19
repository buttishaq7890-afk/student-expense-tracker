// Utils.cpp
#include "../include/Utils.h"
#include <iostream>
using namespace std;

void checkInput()
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Please enter a valid number.";
    }
}

void checkAmount(double a)
{
    if (a <= 0) throw "Amount must be greater than 0.";
}

void checkDate(string d)
{
    if (d.length() != 10 || d[4] != '-' || d[7] != '-') throw "Date must be in YYYY-MM-DD format.";
}
