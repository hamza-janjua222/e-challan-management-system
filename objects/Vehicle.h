#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>
using namespace std;

const int BLACKLIST_THRESHOLD = 5; // Number of violations after which a vehicle is blacklisted

class LinkedList; // forward declaration for linked list 

class Vehicle
{
public:

    string registrationNo;
    string ownerName;
    string city;
    string vehicleType;
    string makeModel;
    int year;
    int violationCount;
    bool isBlacklisted;
    LinkedList* historyHead; // pointer to the vehicle's challan history list

    Vehicle();
    Vehicle(string regNo, string owner, string c, string vType,string model,int yr);
    ~Vehicle();
    void display();
    void displaySummary();
};

#endif // VEHICLE_H