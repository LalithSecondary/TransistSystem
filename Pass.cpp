#include <iostream>
#include <string>
#include "colors.hpp"
using namespace std;

class Pass {
protected:
    string name;
    int age;
    string passId;
    string passType;
    double balance;

public:
    Pass(string n="", int a=0, string id="REG-000", double bal=0, string type="REGULAR")
        : name(n), age(a), passId(id), balance(bal), passType(type) {}

    virtual void displayInfo() const {
        cout << BLUE << BOLD << "\n===== PASS INFO =====\n" << RESET;
        cout << YELLOW << "Name      : " << RESET << name << endl;
        cout << YELLOW << "Age       : " << RESET << age << endl;
        cout << YELLOW << "ID        : " << RESET << passId << endl;
        cout << YELLOW << "Type      : " << RESET << passType << endl;
        cout << YELLOW << "Balance   : " << RESET << balance << endl;
    }

    Pass& operator+=(double amount) {
        balance += amount;
        return *this;
    }

    virtual double calculateFare(double baseFare) const = 0;

    void deductFare(double fare) {
        if (fare > balance) {
            cout << RED << CROSS << " Insufficient Balance!" << RESET << endl;
            return;
        }
        balance -= fare;
        cout << GREEN << TICK << " Fare Deducted: " << fare << RESET << endl;
    }

    double getBalance() const { return balance; }
    string getId() const { return passId; }
    string getType() const { return passType; }
};

// STUDENT PASS (30% OFF)
class StudentPass : public Pass {
public:
    StudentPass(string n, int a, string id, double bal)
        : Pass(n, a, id, bal, "STUDENT") {}

    double calculateFare(double baseFare) const override {
        return baseFare * 0.70;
    }
};

// SENIOR PASS (50% OFF)
class SeniorPass : public Pass {
public:
    SeniorPass(string n, int a, string id, double bal)
        : Pass(n, a, id, bal, "SENIOR") {}

    double calculateFare(double baseFare) const override {
        return baseFare * 0.50;
    }
};

// REGULAR PASS (NO DISCOUNT)
class RegularPass : public Pass {
public:
    RegularPass(string n, int a, string id, double bal)
        : Pass(n, a, id, bal, "REGULAR") {}

    double calculateFare(double baseFare) const override {
        return baseFare;
    }
};

