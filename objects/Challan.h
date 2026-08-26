#ifndef CHALLAN_H
#define CHALLAN_H

#include <iostream>
#include <string>
using namespace std;

class Challan
{
public:

    int challanId;
    string vehicleRegNo;
    string violationType;
    int fineAmount;
    string status;
    string date;
    string location;

    Challan();
    Challan(int id, string regNo, string vType,string s,string d,string loc);
    int getFineAmount();
    void display();
};

#endif //CHALLAN_H