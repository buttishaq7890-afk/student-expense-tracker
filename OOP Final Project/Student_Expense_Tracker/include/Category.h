// Category.h
#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>

using namespace std;

class Category
{
    string names[20];
    int count;

public:
    Category();

    bool exists(string n);
    void add(string n);
    void save(string file);
    void load(string file);
    void show();
};

#endif
