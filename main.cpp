#include <iostream>
#include "colors.hpp"
#include "TransitSystem.cpp"
using namespace std;

int main()
{
    enableANSI();
    TransitSystem metro;
    metro.loadHistory();

    int ch;
    while (true)
    {
        cout << "\n╔══════════════════════════════════╗\n";
        cout << "║ " << BLUE << BOLD << " SMART METRO TRANSIT SYSTEM" << RESET << " ║\n";
        cout << "╚══════════════════════════════════╝\n";

        cout << "\n1.Create Pass\n2.View Passes\n3.Start Journey\n4.View History\n5.Recharge\n0.Exit\n> ";
        cin >> ch;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << RED << "Invalid input! Please enter a number." << RESET << endl;
            continue;
        }

        switch (ch)
        {
        case 1:
            metro.createPass();
            break;
        case 2:
            metro.showAllPasses();
            break;
        case 3:
            metro.startJourney();
            break;
        case 4:
            metro.showHistory();
            break;
        case 5:
            metro.rechargePass();
            break;
        case 0:
            return 0;
        default:
            cout << RED << "Invalid choice!" << RESET << endl;
        }
    }
}
