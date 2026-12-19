// Budget.cpp
#include "../include/Budget.h"
#include <iostream>
using namespace std;

Budget::Budget() { limit = 0; }

void Budget::setLimit(double l)
{
    if (l < 0) throw "Budget cannot be negative.";
    limit = l;
}

double Budget::getLimit() { return limit; }

void Budget::checkAlert(double spent)
{
    if (limit > 0 && spent > limit)
        cout << "!! ALERT: Budget exceeded by Rs " << spent - limit << endl;
}
