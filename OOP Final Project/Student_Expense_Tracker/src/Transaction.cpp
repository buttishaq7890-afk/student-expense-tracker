// Transaction.cpp
#include "../include/Transaction.h"
#include "../include/Utils.h"
using namespace std;

Transaction::Transaction(int i, double a, string d, string c)
{
    checkAmount(a);
    checkDate(d);
    id = i;
    amount = a;
    date = d;
    category = c;
}

Transaction::~Transaction() {}

int Transaction::getId() { 
    return id; 
}
double Transaction::getAmount() { 
    return amount; 
}
string Transaction::getDate() { 
    return date; 
}
string Transaction::getCategory() { 
    return category; 
}

void Transaction::setAmount(double a) {
    checkAmount(a); amount = a; 
}
void Transaction::setDate(string d) { 
    checkDate(d); date = d; 
}
void Transaction::setCategory(string c) { 
    category = c; 
}
