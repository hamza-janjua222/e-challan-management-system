#ifndef HASHTABLE_H
#define HASHTABLE_H

#include<iostream>
#include<string>
#include "../objects/Vehicle.h"

using namespace std;
//global constants
const int arrSize = 100; // Size of the hash table ( 100 vehicles can be registered )
const int EMPTY = 0;     // State of an empty slot in the hash table
const int FULL = 1;      // State of a slot containing a vehicle
const int DELETED = 2;   // State of a slot that has been deleted

class HashTable
{
public:

    Vehicle VehicleList[arrSize]; // Array to store the vehicles
    int state[arrSize];     // Array to store the state of each slot in the hash table

    HashTable();
    int hashFunction(string regNo);     //converts the regNum into an index
    bool insertVehicle(Vehicle v);             //inserts a vehicle into the hash table
    Vehicle* searchVehicle(string regNo);      //searches for a vehicle in the hash table
    bool deleteVehicle(string regNo);     //deletes a vehicle from the hash table
    void display();                     //displays all registered vehicles
};

#endif