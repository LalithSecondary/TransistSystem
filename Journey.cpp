#include <iostream>
#include <string>
#include <ctime>
#include "colors.hpp"
using namespace std;

class Journey {
private:
    string fromZone;
    string toZone;
    double fare;
    string timestamp;

    string getCurrentTime() {
        time_t now = time(0);
        tm *ltm = localtime(&now);

        char buf[30];
        sprintf(buf, "%02d-%02d-%04d %02d:%02d",
                ltm->tm_mday,
                ltm->tm_mon + 1,
                ltm->tm_year + 1900,
                ltm->tm_hour,
                ltm->tm_min);
        return string(buf);
    }

public:
    Journey(string from="", string to="", double f=0)
        : fromZone(from), toZone(to), fare(f) {
        timestamp = getCurrentTime();
    }

    void display() const {
        cout << CYAN << BOLD << "\n--- Journey Receipt ---\n" << RESET;
        cout << YELLOW << "From : " << RESET << fromZone << endl;
        cout << YELLOW << "To   : " << RESET << toZone << endl;
        cout << YELLOW << "Fare : " << RESET << fare << endl;
        cout << YELLOW << "Time : " << RESET << timestamp << endl;
    }

    string toCSV() const {
        return fromZone + "," + toZone + "," + to_string(fare) + "," + timestamp;
    }
};

