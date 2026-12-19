// main.cpp
#include <iostream>
#include <string>
#include <fstream>
#include "../include/Utils.h"
#include "../include/User.h"
using namespace std;

void summary(User& u)
{
    double inc = u.totalOf("Income");
    double exp = u.totalOf("Expense");

    cout << "\n----- SUMMARY REPORT -----\n";
    cout << "Total Income  : Rs " << inc << endl;
    cout << "Total Expense : Rs " << exp << endl;
    cout << "Balance       : Rs " << inc - exp << endl;
    cout << "Monthly Budget: Rs " << u.budget.getLimit() << endl;
    cout << "--------------------------\n";
}

void userMenu(User& u)
{
    int choice = -1, id;
    double amt;
    string date, cat;

    do
    {
        cout << "\n===== Welcome " << u.getUsername() << " =====\n";
        cout << "1. Add Expense\n";
        cout << "2. Add Income\n";
        cout << "3. Edit Record\n";
        cout << "4. Delete Record\n";
        cout << "5. Add Category\n";
        cout << "6. Set Monthly Budget\n";
        cout << "7. Search (date/category)\n";
        cout << "8. View History\n";
        cout << "9. Summary Report\n";
        cout << "0. Logout\n";
        cout << "Choice: ";

        try
        {
            cin >> choice;
            checkInput();

            if (choice == 1 || choice == 2)
            {
                u.categories.show();

                cout << "Amount: ";
                cin >> amt;
                checkInput();

                cout << "Date (YYYY-MM-DD): ";
                cin >> date;

                cout << "Category: ";
                cin >> cat;

                if (!u.categories.exists(cat)) throw "Unknown category!";

                if (choice == 1) u.addExpense(amt, date, cat);
                else u.addIncome(amt, date, cat);
            }
            else if (choice == 3)
            {
                cout << "Record ID: ";
                cin >> id;
                checkInput();

                Transaction* t = u.find(id);

                cout << "New amount: ";
                cin >> amt;
                checkInput();

                cout << "New date: ";
                cin >> date;

                cout << "New category: ";
                cin >> cat;

                checkAmount(amt);
                checkDate(date);
                if (!u.categories.exists(cat)) throw "Unknown category!";

                t->setAmount(amt);
                t->setDate(date);
                t->setCategory(cat);

                cout << "Updated.\n";
            }
            else if (choice == 4)
            {
                cout << "Record ID: ";
                cin >> id;
                checkInput();

                u.remove(id);
                cout << "Deleted.\n";
            }
            else if (choice == 5)
            {
                cout << "New category: ";
                cin >> cat;
                u.categories.add(cat);
            }
            else if (choice == 6)
            {
                cout << "Monthly budget: ";
                cin >> amt;
                checkInput();
                u.budget.setLimit(amt);
            }
            else if (choice == 7)
            {
                cout << "Enter date or category: ";
                cin >> cat;
                u.search(cat);
            }
            else if (choice == 8) u.showAll();
            else if (choice == 9) summary(u);
            else if (choice != 0) throw "Invalid choice. Enter 0 to 9.";

            u.save();
        }
        catch (const char* msg)
        {
            cout << "Error: " << msg << endl;
            choice = -1;
        }

    } while (choice != 0);
}

User* createUser(string name, string pass)
{
    User* u = new User(name, pass);
    try
    {
        u->load();
    }
    catch (const char* msg)
    {
        cout << "Error loading data of " << name << ": " << msg << endl;
    }
    return u;
}

int main()
{
    User* users[10];
    int userCount = 0, choice = -1;
    string name, pass;

    ifstream f("data/users.txt");
    while (userCount < 10 && f >> name >> pass)
        users[userCount++] = createUser(name, pass);
    f.close();

    do
    {
        cout << "\n*** STUDENT EXPENSE TRACKER ***\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        try
        {
            cin >> choice;
            checkInput();

            if (choice == 1)
            {
                if (userCount == 10) throw "No more accounts allowed.";

                cout << "Username: ";
                cin >> name;

                cout << "Password: ";
                cin >> pass;

                for (int i = 0; i < userCount; i++)
                    if (users[i]->getUsername() == name) throw "Username already taken.";

                users[userCount++] = new User(name, pass);

                ofstream out("data/users.txt", ios::app);
                out << name << " " << pass << endl;

                cout << "Account created.\n";
            }
            else if (choice == 2)
            {
                cout << "Username: ";
                cin >> name;

                cout << "Password: ";
                cin >> pass;

                bool ok = false;

                for (int i = 0; i < userCount && !ok; i++)
                {
                    if (users[i]->getUsername() == name && users[i]->checkPassword(pass))
                    {
                        ok = true;
                        userMenu(*users[i]);
                    }
                }

                if (!ok) throw "Wrong username or password.";
            }
            else if (choice != 0) throw "Invalid choice. Enter 0, 1 or 2.";
        }
        catch (const char* msg)
        {
            cout << "Error: " << msg << endl;
            choice = -1;
        }

    } while (choice != 0);

    for (int i = 0; i < userCount; i++)
        delete users[i];

    return 0;
}
