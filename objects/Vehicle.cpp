#include "Vehicle.h"
#include "../structures/LinkedList.h"
using namespace std;

Vehicle::Vehicle()
{
    registrationNo = "";
    ownerName = "";
    city = "";
    vehicleType = "";
    makeModel = "";
    year = 0;
    violationCount = 0;
    isBlacklisted = false;
    historyHead = NULL;
}

Vehicle::Vehicle(string regNo,string owner, string c,string vType,string model,int yr)
{
    registrationNo = regNo;
    ownerName = owner;
    city = c;
    vehicleType = vType;
    makeModel = model;
    year = yr;
    violationCount = 0;
    isBlacklisted = false;
    historyHead = NULL;
}

Vehicle::~Vehicle()
{
    if(historyHead != NULL)
    {
        delete historyHead;
        historyHead = NULL;
    }
}

void Vehicle::display()
{
    cout << "\nVehicle Details\n";
    cout << "--------------------------"<<endl;
    cout << "Registration No : " << registrationNo << endl;
    cout << "Owner Name      : " << ownerName << endl;
    cout << "City            : " << city << endl;
    cout << "Vehicle Type    : " << vehicleType << endl;
    cout << "Make / Model    : " << makeModel << endl;
    cout << "Year            : " << year << endl;
    cout << "Violations      : " << violationCount << endl;
    if(isBlacklisted)
    {
        cout << "Blacklisted     : Yes" << endl;
    }
    else
    {
        cout << "Blacklisted     : No" << endl;
    }
    cout << "--------------------------"<<endl;
}

void Vehicle::displaySummary()
{
    cout << registrationNo << " | "
        << ownerName << " | "
        << city << " | "
        << vehicleType << " | "
        << violationCount << " Violations";

    if(isBlacklisted)
    {
        cout << " [BLACKLISTED]";
    }

    cout << endl;
}