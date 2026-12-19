// User.h
#ifndef USER_H
#define USER_H

#include <string>
#include "Transaction.h"
#include "Category.h"
#include "Budget.h"

using namespace std;

const int MAX = 100;

class User
{
    string username, password;
    Transaction* list[MAX];
    int count, nextId;

public:
    Category categories;
    Budget budget;

    User(string u, string p);
    ~User();

    string getUsername();
    bool checkPassword(string p);

    double totalOf(string type);
    void addExpense(double a, string d, string c);
    void addIncome(double a, string d, string c);
    Transaction* find(int id);
    void remove(int id);
    void showAll();
    void search(string key);

    void save();
    void load();
};

#endif
