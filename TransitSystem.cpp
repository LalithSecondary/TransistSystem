#include <iostream>
#include <fstream>
#include <vector>
#include "Pass.cpp"
#include "Journey.cpp"
using namespace std;

class TransitSystem {
private:
    vector<Pass*> passes;
    vector<Journey> history;

    vector<vector<int>> fareMatrix = {
        {0,15,25,35,45},
        {15,0,20,30,40},
        {25,20,0,25,35},
        {35,30,25,0,25},
        {45,40,35,25,0}
    };

    int idCounter = 1;

    int zoneIndex(string z) {
        string zones = "ABCDE";
        return zones.find(z);
    }

    double getBaseFare(string from, string to) {
        return fareMatrix[zoneIndex(from)][zoneIndex(to)];
    }

    string generateId(string type) {
        string prefix =
            type=="STUDENT" ? "STU-" :
            type=="SENIOR" ? "SNR-" : "REG-";

        return prefix + to_string(idCounter++);
    }

public:

    // LOAD HISTORY
    void loadHistory() {
        ifstream file("journeys.txt");
        if (!file) return;

        string from, to, fare, time;
        while (getline(file, from, ',') &&
               getline(file, to, ',') &&
               getline(file, fare, ',') &&
               getline(file, time)) {
            history.push_back(Journey(from, to, stod(fare)));
        }
        file.close();
    }

    // SAVE HISTORY
    void saveHistory() {
        ofstream file("journeys.txt");
        for (auto &j : history)
            file << j.toCSV() << "\n";
        file.close();
    }

    void createPass() {
        string name;
        int age, choice;
        double bal;

        cout << CYAN << "Name: " << RESET;
        cin >> name;
        cout << CYAN << "Age: " << RESET;
        cin >> age;
        cout << CYAN << "Initial Balance: " << RESET;
        cin >> bal;

        cout << "\n1.Student\n2.Senior\n3.Regular\n> ";
        cin >> choice;

        Pass* p;
        if (choice == 1)
            p = new StudentPass(name, age, generateId("STUDENT"), bal);
        else if (choice == 2)
            p = new SeniorPass(name, age, generateId("SENIOR"), bal);
        else
            p = new RegularPass(name, age, generateId("REGULAR"), bal);

        passes.push_back(p);
        cout << GREEN << TICK << " Pass Created!" << RESET << endl;
        p->displayInfo();
    }

    void showAllPasses() {
        for (auto p : passes) p->displayInfo();
    }

    void rechargePass() {
        string id;
        double amount;

        cout << CYAN << "Enter Pass ID: " << RESET;
        cin >> id;

        Pass* f = nullptr;
        for (auto p : passes)
            if (p->getId() == id) f = p;

        if (!f) return;

        cout << CYAN << "Amount: " << RESET;
        cin >> amount;
        (*f) += amount;
        cout << GREEN << TICK << " New Balance: " << f->getBalance() << RESET << endl;
    }

    void startJourney() {
        string id, from, to;

        cout << CYAN << "Pass ID: " << RESET;
        cin >> id;

        Pass* f = nullptr;
        for (auto p : passes)
            if (p->getId() == id) f = p;

        if (!f) {
            cout << RED << "Not Found" << RESET << endl;
            return;
        }

        cout << "From (A-E): ";
        cin >> from;
        cout << "To (A-E): ";
        cin >> to;

        double fare = getBaseFare(from,to);
        double finalFare = f->calculateFare(fare);
        f->deductFare(finalFare);

        Journey j(from,to,finalFare);
        history.push_back(j);
        saveHistory();
        j.display();
    }

    void showHistory() {
        for (auto &j : history) j.display();
    }
};

