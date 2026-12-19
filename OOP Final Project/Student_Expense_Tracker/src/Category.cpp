// Category.cpp
#include "../include/Category.h"
#include <iostream>
#include <fstream>
using namespace std;

Category::Category()
{
    names[0] = "Food";
    names[1] = "Transport";
    names[2] = "Books";
    names[3] = "Allowance";
    count = 4;
}

bool Category::exists(string n)
{
    for (int i = 0; i < count; i++)
        if (names[i] == n) return true;
    return false;
}

void Category::add(string n)
{
    if (exists(n)) throw "Category already exists.";
    if (count >= 20) throw "Category list full.";
    names[count++] = n;
}

void Category::save(string file)
{
    ofstream f(file);
    for (int i = 0; i < count; i++)
        f << names[i] << endl;
}

void Category::load(string file)
{
    ifstream f(file);
    if (!f) return;

    count = 0;
    while (count < 20 && f >> names[count])
        count++;
}

void Category::show()
{
    cout << "Categories: ";
    for (int i = 0; i < count; i++)
        cout << names[i] << "  ";
    cout << endl;
}
