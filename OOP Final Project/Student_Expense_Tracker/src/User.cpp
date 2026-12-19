// User.cpp
#include "../include/User.h"
#include "../include/Expense.h"
#include "../include/Income.h"
#include <iostream>
#include <fstream>
using namespace std;

User::User(string u, string p)
{
    username = u;
    password = p;
    count = 0;
    nextId = 1;
}

User::~User()
{
    for (int i = 0; i < count; i++)
        delete list[i];
}

string User::getUsername() { return username; }
bool User::checkPassword(string p) { return password == p; }

double User::totalOf(string type)
{
    double sum = 0;
    for (int i = 0; i < count; i++)
        if (list[i]->getType() == type)
            sum += list[i]->getAmount();
    return sum;
}

void User::addExpense(double a, string d, string c)
{
    if (count == MAX) throw "Storage full.";
    list[count++] = new Expense(nextId++, a, d, c);
    budget.checkAlert(totalOf("Expense"));
}

void User::addIncome(double a, string d, string c)
{
    if (count == MAX) throw "Storage full.";
    list[count++] = new Income(nextId++, a, d, c);
}

Transaction* User::find(int id)
{
    for (int i = 0; i < count; i++)
        if (list[i]->getId() == id) return list[i];
    throw "Record not found.";
}

void User::remove(int id)
{
    for (int i = 0; i < count; i++)
    {
        if (list[i]->getId() == id)
        {
            delete list[i];
            for (int j = i; j < count - 1; j++)
                list[j] = list[j + 1];
            count--;
            return;
        }
    }
    throw "Record not found.";
}

void User::showAll()
{
    if (count == 0) cout << "No records yet.\n";
    for (int i = 0; i < count; i++)
        list[i]->display();
}

void User::search(string key)
{
    bool found = false;
    for (int i = 0; i < count; i++)
    {
        if (list[i]->getDate() == key || list[i]->getCategory() == key)
        {
            list[i]->display();
            found = true;
        }
    }
    if (!found) throw "No matching records.";
}

void User::save()
{
    ofstream f("data/" + username + "_data.txt");
    f << budget.getLimit() << endl;

    for (int i = 0; i < count; i++)
        f << list[i]->getId() << " " << list[i]->getType() << " " << list[i]->getAmount() << " "
          << list[i]->getDate() << " " << list[i]->getCategory() << endl;

    categories.save("data/" + username + "_categories.txt");
}

void User::load()
{
    categories.load("data/" + username + "_categories.txt");

    ifstream f("data/" + username + "_data.txt");
    if (!f) return;

    double limit = 0;
    f >> limit;
    budget.setLimit(limit);

    int i;
    double a;
    string type, d, c;

    while (count < MAX && f >> i >> type >> a >> d >> c)
    {
        if (type == "Expense") list[count] = new Expense(i, a, d, c);
        else list[count] = new Income(i, a, d, c);
        count++;
        nextId = i + 1;
    }
}
