#include "Challan.h"
using namespace std;

Challan::Challan()
{
    challanId = 0;
    vehicleRegNo = "";
    violationType = "";
    fineAmount = 0;
    status = "";
    date = "";
    location = "";
}

Challan::Challan(int id,string regNo,string vType,string s,string d,string loc)
{
    challanId = id;
    vehicleRegNo = regNo;
    violationType = vType;
    status = s;
    date = d;
    location = loc;
    fineAmount = getFineAmount();
}

int Challan::getFineAmount()
{
    if(violationType == "Signal Break")
    {
        return 2000;
    }
    else if(violationType == "Over Speed")
    {
        return 3000;
    }
    else if(violationType == "No Helmet")
    {
        return 1500;
    }
    else if(violationType == "Wrong Parking")
    {
        return 1000;
    }
    return 500;
}

void Challan::display()
{
    cout << "\nChallan Details\n";
    cout << "--------------------------"<<endl;
    
    cout << "Challan ID      : " << challanId << endl;
    cout << "Vehicle Reg No  : " << vehicleRegNo << endl;
    cout << "Violation Type  : " << violationType << endl;
    cout << "Fine Amount     : " << fineAmount << endl;
    cout << "Status          : " << status << endl;
    cout << "Date            : " << date << endl;
    cout << "Location        : " << location << endl;
    cout << "--------------------------"<<endl;
}