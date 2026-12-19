// Budget.h
#ifndef BUDGET_H
#define BUDGET_H

using namespace std;

class Budget
{
    double limit;

public:
    Budget();

    void setLimit(double l);
    double getLimit();
    void checkAlert(double spent);
};

#endif
