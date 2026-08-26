#ifndef VEHICLEMGMT_H
#define VEHICLEMGMT_H

#include <iostream>
#include <string>
#include "../objects/Vehicle.h"
#include "../structures/HashTable.h"
#include "../structures/LinkedList.h"
using namespace std;

void registerVehicle(HashTable& hashtable)
{
    Vehicle v;

    cout << "\n--- Register Vehicle ---" << endl;
    cout << "Enter Registration No : ";
    cin >> v.registrationNo;
    cin.ignore();
    cout << "Enter Owner Name      : ";
    getline(cin, v.ownerName);

    cout << "Available Cities      : " << endl;
    cout << "  Islamabad | Rawalpindi | Lahore | Karachi" << endl;
    cout << "Enter City            : ";
    getline(cin, v.city);

    cout << "Vehicle Types         : Car | Bike | Truck | Bus | Rickshaw" << endl;
    cout << "Enter Vehicle Type    : ";
    getline(cin, v.vehicleType);
    
    cout << "Enter Make/Model      : ";
    getline(cin, v.makeModel);
    cout << "Enter Year            : ";
    cin >> v.year;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number." << endl;
        v.year=2005;
    }
    v.violationCount = 0;
    v.isBlacklisted  = false;
    v.historyHead    = NULL;

    hashtable.insertVehicle(v);
}

void searchVehicle(HashTable& hashtable)
{
    string regNo;
    cout << "\n--- Search Vehicle ---" << endl;
    cout << "Enter Registration No : ";
    cin >> regNo;

    Vehicle* vehicle = hashtable.searchVehicle(regNo);

    if(vehicle != NULL)
    {
        vehicle->display();
        if(vehicle->isBlacklisted)
        {
            cout << "WARNING: This vehicle is BLACKLISTED!" << endl;
        }
    }
}

void deleteVehicle(HashTable& hashtable)
{
    string regNo;
    cout << "\n--- Delete Vehicle ---" << endl;
    cout << "Enter Registration No : ";
    cin >> regNo;

    hashtable.deleteVehicle(regNo);
}

void displayAllVehicles(HashTable& hashtable)
{
    hashtable.display();
}

void viewVehicleHistory(HashTable& hashtable)
{
    string regNo;
    cout << "\n--- Vehicle History ---" << endl;
    cout << "Enter Registration No : ";
    cin >> regNo;

    Vehicle* vehicle = hashtable.searchVehicle(regNo);

    if(vehicle != NULL)
    {
        if(vehicle->historyHead == NULL)
        {
            cout << "No challan history found." << endl;
        }
        else
        {
            LinkedList* list = vehicle->historyHead; // link list of challans for the vehicle
            list->display();
        }
    }
}

#endif