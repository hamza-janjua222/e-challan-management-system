#include "HashTable.h"

using namespace std;

HashTable::HashTable() 
{
	for (int i = 0; i < arrSize; i++) 
	{
		state[i] = EMPTY;
	}
}
int HashTable::hashFunction(string regNo) // polynomial rolling hash function
{
	int hash = 0;
	for (int i = 0; i < regNo.length(); i++) 
	{
		hash = (hash + regNo[i]) %arrSize; // sums the ASCII values of characters in registration number
	}
	return hash;
}
bool HashTable::insertVehicle(Vehicle v) 
{
	int index = hashFunction(v.registrationNo);
	for (int i = 0; i < arrSize; i++) 
	{
		int position = (index + i) % arrSize; // Linear probing to find the next available slot
		if (state[position] == FULL && VehicleList[position].registrationNo == v.registrationNo) 
		{
			cout << "Vehicle already exists" << endl;
			return false;
		}
		if (state[position] == EMPTY || state[position] == DELETED) 
		{
			VehicleList[position] = v;
			state[position] = FULL;
			cout << "Vehicle registered" << endl;
			return true;
		}
	}
	cout << "Cannot register vehicle" << endl; // hash table is full
	return false;
}
Vehicle* HashTable::searchVehicle(string regNo) 
{
	int index = hashFunction(regNo);
	for (int i = 0; i < arrSize; i++)
	{
		int position = (index + i) % arrSize; // Linear probing to find the vehicle
		if (state[position] == EMPTY) 
		{
			cout << "Vehicle not found" << endl;
			break;
		}
		if (state[position] == FULL && VehicleList[position].registrationNo == regNo) 
		{
			cout << "Vehicle found" << endl;
			return &VehicleList[position];
		}
	}
	return NULL;
}
bool HashTable::deleteVehicle(string regNo) 
{
	int index = hashFunction(regNo);
	for (int i = 0; i < arrSize; i++) 
	{
		int position = (index + i) % arrSize; // Linear probing to find the vehicle
		if (state[position] == EMPTY)
		{
			cout << "Vehicle not found" << endl;
			break;
		}
		if (state[position] == FULL && VehicleList[position].registrationNo == regNo)
		{
			state[position] = DELETED;
			cout << "Vehicle deleted" << endl;
			return true;
		}
	}
	cout << "Vehicle not found" << endl;
	return false;
}
void HashTable::display() 
{
	cout << "\nRegistered Vehicles\n";
	for (int i = 0; i < arrSize; i++) 
	{
		if (state[i] == FULL) // Display only registered vehicles
		{
			VehicleList[i].displaySummary();
		}
	}
}